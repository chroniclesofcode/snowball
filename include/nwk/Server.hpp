#pragma once
#include "nwk/Common.hpp"
#include <unordered_map>
#include <mutex>

namespace nwk {

template <typename T>
class Server_Interface {
public:
    Server_Interface(uint16_t port) 
    : m_asioAcceptor(m_asioContext, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port)) {
    }

    virtual ~Server_Interface() {
        stop();
    }

    bool start() {
        try {
            // issue work before starting context
            waitForClientConn();
            tContext = std::thread([&]() { m_asioContext.run(); });
        } catch (std::exception &e) {
            std::cerr << "Server Exception: " << e.what() << '\n';
            return false;
        }
        std::cout << "Server Started!\n";
        return true;
    }

    bool stop() {
        m_asioContext.stop();
        if (tContext.joinable()) tContext.join();

        std::cout << "Server Stopped!\n";
        return true;
    }

    // Asio async
    void waitForClientConn() {
        m_asioAcceptor.async_accept([&](std::error_code ec, asio::ip::tcp::socket socket) {
            if (!ec) {
                std::cout << "Success! New Connection: " << socket.remote_endpoint() << '\n';
                std::shared_ptr<connection<T>> newconn =
                    std::make_shared<connection<T>>(connection<T>::owner::server, 
                        m_asioContext, std::move(socket), m_qIn);
                
                if (onClientConn(newconn)) {
                    {
                        std::lock_guard<std::mutex> lock(dqMtx);
                        m_dqConn.push_back(std::move(newconn));
                    }
                    // Connect + Increment ID, only servers can have IDs
                    m_dqConn.back()->connectToClient(this, IDCOUNTER++);
                    std::cout << "Connection Approved : " << m_dqConn.back()->getId() << '\n';
                } else {
                    std::cout << "Connection Denied\n";
                }
            } else {
                std::cout << "Server Connection Error: " << ec.message() << '\n';
            }

            waitForClientConn();
        });
    }

    void msgClient(std::shared_ptr<connection<T>> client, const msg<T> &data) {
        if (client && client->isConnected()) {
            client->send(data);
        } else {
            onClientDisconnect(client);
            client.reset();
            m_dqConn.erase(std::remove(m_dqConn.begin(), m_dqConn.end(), client), m_dqConn.end());
        }
    }

    void msgBroadcast(const msg<T> &data, std::shared_ptr<connection<T>> ignore = nullptr) {
        bool invalid = false;
        for (auto &client : m_dqConn) {
            if (client && client->isConnected()) {
                if (client != ignore) {
                    client->send(data);
                }
            } else {
                onClientDisconnect(client);
                client.reset();
                invalid = true;
            }
        }
        if (invalid) {
            // Erases all nullptrs since we did client.reset() in main loop for invalids
            m_dqConn.erase(
                std::remove(m_dqConn.begin(), m_dqConn.end(), nullptr), m_dqConn.end());
        }
    }

    void msgBroadcast(const msg<T> &data, std::unordered_map<uint32_t, uint8_t> &ignore) {
        bool invalid = false;
        for (auto &client : m_dqConn) {
            if (client && client->isConnected()) {
                if (!ignore[client->getId()]) {
                    client->send(data);
                }
            } else {
                onClientDisconnect(client);
                client.reset();
                invalid = true;
            }
        }
        if (invalid) {
            // Erases all nullptrs since we did client.reset() in main loop for invalids
            m_dqConn.erase(
                std::remove(m_dqConn.begin(), m_dqConn.end(), nullptr), m_dqConn.end());
        }
    }


    // Note: size_t = -1 sets it to MAX since unsigned
    void update(size_t mxMsg = -1, bool emptySleep = false) {
        if (emptySleep) {
            m_qIn.wait();
        }
        size_t nMsgs = 0;
        while (nMsgs < mxMsg && !m_qIn.empty()) {
            owned_msg<T> msg;
            m_qIn.pop(msg);
            onMsg(msg.remote, msg.message);
        }
    }

    // Getter - race condition with asioAcceptor?
    std::size_t getNumberOfConnections() {
        std::lock_guard<std::mutex> lock(dqMtx);
        return m_dqConn.size();
    }

protected:
    /* OVERRIDE THESE IN YOUR SUBCLASSES */

    // You can reject connections if you want
    virtual bool onClientConn(std::shared_ptr<connection<T>> client) {
        return true;
    }

    // Do something when someone disconnects
    virtual void onClientDisconnect(std::shared_ptr<connection<T>> client) {

    }

    // When message arrives
    virtual void onMsg(std::shared_ptr<connection<T>> client, msg<T> &msg) {

    }
public:

    virtual void onClientValidated(std::shared_ptr<connection<T>> client) {

    }

protected:
    chroniqueue::mutex_queue<owned_msg<T>> m_qIn;
    std::deque<std::shared_ptr<connection<T>>> m_dqConn;
    asio::io_context m_asioContext;
    std::thread tContext;

    // Gets sockets of clients
    asio::ip::tcp::acceptor m_asioAcceptor;
    std::mutex dqMtx;
    uint32_t IDCOUNTER = 10000;
};

}