#include <iostream>
#include <boost/asio.hpp>
#include <atomic>
#include "HttpConnection.h"
#include "AsioIOContextPool.h"
#include "CServer.h"

int main()
{
    try
    {
        boost::asio::io_context context;
        short int port = 8080;
        std::shared_ptr<CServer> server = std::make_shared<CServer>(context, port);
        server->Start();
        context.run();
    }
    catch (const std::exception& e)
    {
        std::cout << "e is: " << e.what() << std::endl;
    }
}

