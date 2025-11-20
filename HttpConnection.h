#pragma once
#include <boost/beast.hpp>
#include <boost/asio.hpp>
#include <map>

class LogicSystem;

class HttpConnection : public std::enable_shared_from_this<HttpConnection>
{
	friend class LogicSystem;
public:
	HttpConnection(boost::asio::io_context& context);
public:
	boost::asio::ip::tcp::socket& GetSocket();
	// 读取对端发送的消息
	void Start();
	void HandleRequest();
	void HandleResponse();
	void ParseParameters();
private:
	// socket 进行通信
	boost::asio::ip::tcp::socket m_socket;
	// 缓冲区接收客户端发送的数据
	boost::beast::flat_buffer m_buffer{ 8192 };
	// http 请求
	boost::beast::http::request_parser<boost::beast::http::dynamic_body> m_request;
	// http 响应
	boost::beast::http::response_parser<boost::beast::http::dynamic_body> m_response;
private:
	std::string m_getUrl;
	std::map<std::string, std::string> m_getParameters;
};

