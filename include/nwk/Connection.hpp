#pragma once
#include "Common.hpp"
#include "Message.hpp"
#include "chroniqueue/mutex_queue.hpp"

namespace asio = boost::asio;

namespace nwk {

// Forward declaration of class
template <typename T>
class Server_Interface;

// Class connection to be used by client and server
// possesses a shared_from_this() function which returns an instance
// of a connection<T> shared pointer, created from itself, with the same
// reference counting of the object. 
template <typename T>
class connection : public std::enable_shared_from_this<connection<T>> {
public:
    enum class owner {
        server,
        client,
    };

    connection(owner par, asio::io_context& asioContext, asio::ip::tcp::socket socket, chroniqueue::mutex_queue<nwk::owned_msg<T>>& qin)
        : m_asioContext(asioContext), m_socket(std::move(socket)), m_qIn(qin) {
            owner_type = par;

            if (owner_type == owner::server) {
                handshakeOut = uint64_t(std::chrono::system_clock::now().time_since_epoch().count());
                handshakeCheck = scramble(handshakeOut);
            } else {
                handshakeOut = 0;
                handshakeCheck = 0;
            }
        }
    virtual ~connection() {}


    bool isConnected() const {
        return m_socket.is_open();
    }
    void disconnect() {
        if (isConnected()) {
            asio::post(m_asioContext, [this]() { m_socket.close(); });
        }
    }

    void send(const msg<T> &data) {
        asio::post(m_asioContext, 
        [this, data]() {
            bool has_work = !m_qOut.empty();
            m_qOut.push(data);
            if (!has_work) {
                writeHeader();
            }
        });
    }

    uint32_t getId() const {
        return _id;
    }

    void connectToClient(nwk::Server_Interface<T>* server, uint32_t uid = 0) {
        if (owner_type == owner::server) {
            if (m_socket.is_open()) {
                _id = uid;
                writeValidation();
                readValidation(server);
            }
        }
    }

    void connectToServer(const asio::ip::tcp::resolver::results_type &endpoints) {
         if (owner_type == owner::client) {
            // Request asio attempt to connect to endpoint
            asio::async_connect(m_socket, endpoints, 
                [this](std::error_code ec, asio::ip::tcp::endpoint endpoint) {
                    if (!ec) {
                        readValidation();
                    }
                }
            );
         }
    }

private:
    void readHeader() {
        asio::async_read(m_socket, asio::buffer(&m_msgTmpIn.header, sizeof(msg_header<T>)), 
        [this](std::error_code ec, std::size_t length) {
            if (!ec) {
                if (m_msgTmpIn.header.size > 0) {
                    m_msgTmpIn.body.resize(m_msgTmpIn.header.size);
                    readBody();
                } else {
                    addIncomingQueue();
                }
            } else {
                // Most likely a disconnect occurred, close the socket.
                std::cout << "Read Header failed on ID: " << _id << '\n';
                m_socket.close();
            }
        });
    }

    void readBody() {
        asio::async_read(m_socket, asio::buffer(m_msgTmpIn.body.data(), m_msgTmpIn.body.size()),
        [this](std::error_code ec, std::size_t length) {
            if (!ec) {
                addIncomingQueue();
            } else {
                std::cout << "Read Body failed on ID: " << _id << '\n';
                m_socket.close();
            }
        });
    }

    void writeHeader() {
        asio::async_write(m_socket, asio::buffer(&m_qOut.front().header, sizeof(msg_header<T>)),
        [this](std::error_code ec, std::size_t length) {
            if (!ec) {
                if (m_qOut.front().body.size() > 0) {
                    writeBody();
                } else {
                    m_qOut.pop_front();
                    if (!m_qOut.empty()) {
                        writeHeader();
                    }
                }
            } else {
                std::cout << "Write Header failed on ID: " << _id << '\n';
            }
        });
    }

    void writeBody() {
        asio::async_write(m_socket, asio::buffer(m_qOut.front().body.data(), m_qOut.front().body.size()),
        [this](std::error_code ec, std::size_t length) {
            if (!ec) {
                m_qOut.pop_front();

                if (!m_qOut.empty()) {
                    writeHeader();
                }
            } else {
                std::cout << "Write Body failed on ID: " << _id << '\n';
            }
        });
    }

    void addIncomingQueue() {
        if (owner_type == owner::server) {
            // Tag message with current connection, the server who owns
            // the m_qIn needs to know which connection the message
            // came from (and will know the client etc.)
            m_qIn.push({ this->shared_from_this(), m_msgTmpIn });
        } else {
            m_qIn.push({ nullptr, m_msgTmpIn });
        }

        readHeader();
    }

    void writeValidation() {
        asio::async_write(m_socket, asio::buffer(&handshakeOut, sizeof(uint64_t)),
        [this](std::error_code ec, std::size_t length) {
            if (!ec) {
                if (owner_type == owner::client) {
                    readHeader();
                }
            } else {
                m_socket.close();
            }
        });
    }

    void readValidation(nwk::Server_Interface<T>* server = nullptr) {
        asio::async_read(m_socket, asio::buffer(&handshakeIn, sizeof(uint64_t)),
        [this, server](std::error_code ec, std::size_t length) {
            if (!ec) {
                if (owner_type == owner::server) {
                    if (handshakeIn == handshakeCheck) {
                        std::cout << "Client Validated\n";
                        server->onClientValidated(this->shared_from_this());
                        readHeader();
                    } else {
                        std::cout << "Client Failed Validation! Disconnected from Server.\n";
                        m_socket.close();
                    }
                } else {
                    handshakeOut = scramble(handshakeIn);
                    writeValidation();
                }
            } else {
                std::cout << "Client Disconnected while reading validation\n";
                m_socket.close();
            }
        });
    }

    uint64_t scramble(uint64_t inp) {
        uint64_t out = inp ^ 0xFEDABADCAFEDBABA;
        out = (out & 0xF0F0F0F0F0F0F0F0) >> 4 | (out & 0x0F0F0F0F0F0F0F0F) << 4;
        return out ^ 0xD00D1E54DDCAFE99;
    }

protected:
    // Shared with asio instance
    asio::io_context &m_asioContext;

    // Connection is unique socket to a remote
    asio::ip::tcp::socket m_socket;

    // mutex queue have default size of 64, change queues to an unbounded
    // deque if experiencing any issues...
    chroniqueue::mutex_queue<msg<T>> m_qOut;
    chroniqueue::mutex_queue<owned_msg<T>> &m_qIn;
    owner owner_type = owner::server;
    msg<T> m_msgTmpIn;
    uint32_t _id;

    uint64_t handshakeOut = 0;
    uint64_t handshakeIn = 0;
    uint64_t handshakeCheck = 0;
};

}