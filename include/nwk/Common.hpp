#pragma once
#include <iostream>
#include <vector>
#include <cstring>
#include <system_error>
#include <deque>
#include <algorithm>
#include <memory>
#include <chrono>
#include <boost/asio.hpp>
#include <boost/asio/ts/buffer.hpp>
#include <boost/asio/ts/internet.hpp>
#include "nwk/Connection.hpp"
#include "nwk/Client.hpp"
#include "nwk/Server.hpp"
#include "nwk/Message.hpp"
#include "chroniqueue/mutex_queue.hpp"

namespace asio = boost::asio;