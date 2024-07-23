#pragma once
#include "Common.hpp"
#include <type_traits>

namespace nwk {
    template <typename T>
    struct msg_header {
        T id{}; // T should ideally be an enum
        uint32_t size = 0;
    };

    template <typename T>
    struct msg {
        msg_header<T> header{}; // header
        std::vector<uint8_t> body; // byte-array of data

        size_t size() const {
            return body.size();
        }

        // Operator to output a msg to an output stream. For now it is
        // just ID and size, additional functionality may be added.
        friend std::ostream& operator <<(std::ostream& os, const msg<T>& data) {
            os << "id: " << int(data.header.id) << " size: " << data.header.size;
            return os;
        }

        // Operator to pipe data into a message. E.g.
        // msg << 53 will add 53 into the byte-array of message
        template <typename U>
        friend msg<T>& operator <<(msg<T> &message, const U &data) {
            // do NOT pass a const string into this operator or it will not match
            if constexpr (std::is_same<std::decay_t<U>, std::string>::value) {
                insertString(message, data);
                return message;
            }
            static_assert(std::is_standard_layout<U>::value, "Data too complex to insert into message.");
            size_t sz = message.body.size();
            message.body.resize(message.body.size() + sizeof(U));
            std::memcpy(message.body.data() + sz, &data, sizeof(U));
            message.header.size = message.size();
            return message;
        }

        // Operator to extract data from message
        template <typename U>
        friend msg<T> &operator >>(msg<T> &message, U &data) {
            if constexpr (std::is_same<std::decay_t<U>, std::string>::value) {
                extractString(message, data);
                return message;
            }
            static_assert(std::is_standard_layout<U>::value, "Data too complex to extract from message.");
            size_t sz = message.body.size() - sizeof(U);
            std::memcpy(&data, message.body.data() + sz, sizeof(U));
            message.body.resize(sz);
            message.header.size = message.size();
            return message;
        }
    private:
        static void insertString(msg<T> &message, const std::string& s) {
            size_t sz = message.body.size();
            message.body.resize(message.body.size() + s.size());
            std::memcpy(message.body.data() + sz, s.data(), s.size());
            message.header.size = message.size();
        }

        static void extractString(msg<T> &message, std::string& s) {
            for (uint8_t c : message.body) {
                s += static_cast<char>(c);
            }
            message.body.resize(0);
            message.header.size = 0;
        }

    };

    template <typename T>
    class connection;

    template <typename T>
    struct owned_msg {
        std::shared_ptr<connection<T>> remote = nullptr;
        msg<T> message;

        friend std::ostream &operator<<(std::ostream &os, const owned_msg<T>& data) {
            os << data.message;
            return os;
        }
    };
}