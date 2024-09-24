#pragma once
#include <iostream>
#include <string>
#include <algorithm>
#include <unistd.h>
#include "snowball/Utilities.hpp"
#include "snowball/Server.hpp"
#include "snowball/Client.hpp"
#include "snowball/Shared.hpp"
#include "snowball/Init.hpp"
#include "snowball/Manager.hpp"
#include "snowball/Project.hpp"
#include <boost/asio.hpp>
#include <boost/asio/ts/buffer.hpp>
#include <boost/asio/ts/internet.hpp>

namespace asio = boost::asio;