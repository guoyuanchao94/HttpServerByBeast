#include "HttpConnection.h"
#include <iostream>
#include <boost/url.hpp>
#include "LogicSystem.h"

HttpConnection::HttpConnection(boost::asio::io_context& context):
	m_socket(context)
{
}

boost::asio::ip::tcp::socket& HttpConnection::GetSocket()
{
	return m_socket;
}

void HttpConnection::Start()
{
	try
	{
		auto self = shared_from_this();
		// 从 socket 中读取数据到 m_buffer 中，然后检查 m_buffer 是否可以构成一个完整的报文，再填充 request
		boost::beast::http::async_read(m_socket, m_buffer, m_request, [self](boost::beast::error_code error, std::size_t bytesTransferred) 
		{
			static int count = 0;
			if (error)
			{
				std::cout << "http async read error: " << error.message() << std::endl;
				return;
			}
			std::cout << ++count << " async read bytesTransferred is: " << bytesTransferred << std::endl;
			// 处理 Http 请求
			self->HandleRequest();
		});
	}
	catch (const std::exception& e)
	{
		std::cout << "HttpConnection Start error is: " << e.what() << std::endl;
	}
}

void HttpConnection::HandleRequest()
{
	boost::url_view urlView(m_request.get().target());
	// 根据请求方法进行不同的处理
	if (m_request.get().method() == boost::beast::http::verb::get)
	{
		// 解析参数并获取路径 
		ParseParameters();
		// 交给 LogicSystem 类去进行处理
		// 在这里写的话，很多的 URL 需要处理太多
		bool success = LogicSystem::GetInstance()->HandleGetRequest(m_getUrl, shared_from_this());
		if (success)
		{
			HandleResponse();
			return;
		}

		m_response.get().result(boost::beast::http::status::not_found);
		m_response.get().set(boost::beast::http::field::server, BOOST_BEAST_VERSION_STRING);
		boost::beast::ostream(m_response.get().body()) << "Url Not Found";
		HandleResponse();
	}
	if (m_request.get().method() == boost::beast::http::verb::post)
	{
		bool success = LogicSystem::GetInstance()->HandlePostRequest(m_request.get().target(), shared_from_this());
		if (success)
		{
			HandleResponse();
			return;
		}

		m_response.get().result(boost::beast::http::status::not_found);
		m_response.get().set(boost::beast::http::field::server, BOOST_BEAST_VERSION_STRING);
		boost::beast::ostream(m_response.get().body()) << "Url Not Found";
		HandleResponse();
	}
}

void HttpConnection::HandleResponse()
{
	auto self = shared_from_this();
	// 计算数据的长度和编码
	m_response.get().prepare_payload();
	boost::beast::http::async_write(m_socket, m_response.get(), [self](boost::beast::error_code error, ::std::size_t bytesTransferred)
	{
		if (error)
		{
			std::cout << "http async write error is: " << error.what() << std::endl;
			return;
		}
		static int count = 0;
		++count;
		std::cout << count << " async write bytesTransferred is: " << bytesTransferred << std::endl;
	});
}

void HttpConnection::ParseParameters()
{
	boost::url origionalUrl(m_request.get().target());
	// 获取不带参数的路径
	m_getUrl = origionalUrl.path();
	for (const auto& parameter : origionalUrl.params())
	{
		m_getParameters.insert(std::make_pair(parameter.key, parameter.value));
	}
}
