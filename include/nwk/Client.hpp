#pragma once
#include "nwk/Common.hpp"
#include "chroniqueue/mutex_queue.hpp"

namespace nwk {

template <typename T>
class Client_Interface {
public:

    Client_Interface() : m_socket(m_context) { }

    virtual ~Client_Interface() {
        disconnect();
    }

    bool connect(const std::string &host, const uint16_t port) {
        try {
            m_connection = std::make_unique<connection<T>>(connection<T>::owner::client,
                m_context,
                asio::ip::tcp::socket(m_context),
                m_qIn);
            asio::ip::tcp::resolver resolver(m_context);
            asio::ip::tcp::resolver::results_type m_endpoints = resolver.resolve(host, std::to_string(port));
            m_connection->connectToServer(m_endpoints);
            
            tContext = std::thread([&]() { m_context.run(); });
        } catch(std::exception &e) {
            std::cerr << "Client exception: " << e.what() << '\n';
        return false;
        }
        return true;
    }

    void disconnect() {
        if (isConnected()) {
            m_connection->disconnect();
        }

        m_context.stop();
        if (tContext.joinable()) tContext.join();

        m_connection.reset();
    }

    bool isConnected() {
        if (m_connection) {
            return m_connection->isConnected();
        } 
        return false;
    }

    void send(const msg<T>& msg) {
        if (isConnected()) {
            m_connection->send(msg);
        }
    }

    chroniqueue::mutex_queue<owned_msg<T>>& get_qIn() {
        return m_qIn;
    }
protected:
    // Asio context will do data transfer, but also needs a thread to execute
    // these commands
    asio::io_context m_context;
    std::thread tContext;
    // You need a socket to connect to server, once connected, you can let
    // the connection interface do the connection work
    asio::ip::tcp::socket m_socket;
    std::unique_ptr<connection<T>> m_connection;
private:
    chroniqueue::mutex_queue<owned_msg<T>> m_qIn;
};

}