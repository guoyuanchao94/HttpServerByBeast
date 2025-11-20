#pragma once
#include <memory>
#include <boost/asio.hpp>

class CServer : public std::enable_shared_from_this<CServer>
{
public:
	CServer(boost::asio::io_context& context, short int port);
public:
	void Start();
private:
	// ¼àÌýÁ¬½Ó
	boost::asio::ip::tcp::acceptor m_acceptor;
	boost::asio::io_context& m_conetxt;
};

