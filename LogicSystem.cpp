#include "LogicSystem.h"
#include <nlohmann/json.hpp>
#include <chrono>

LogicSystem::~LogicSystem()
{
}

bool LogicSystem::HandleGetRequest(std::string url, std::shared_ptr<HttpConnection> connection)
{
	//std::cout << __FILE__ << " " << __LINE__ << " address of connection is: " << std::addressof(connection->m_response.get()) << std::endl;
	if (m_getHandlers.find(url) != m_getHandlers.end())
	{
		m_getHandlers[url](connection);
		return true;
	}
	return false;
}

bool LogicSystem::HandlePostRequest(std::string url, std::shared_ptr<HttpConnection> connection)
{
	if (m_postHandlers.find(url) != m_postHandlers.end())
	{
		m_postHandlers[url](connection);
		return true;
	}
	return false;
}

void LogicSystem::RegisterGet(std::string url, HttpHandler handler)
{
	m_getHandlers.insert(std::make_pair(url, handler));
}

void LogicSystem::RegisterPost(std::string url, HttpHandler handler)
{
	m_postHandlers.insert(std::make_pair(url, handler));
}

LogicSystem::LogicSystem()
{
	RegisterGet("/get_name", [](std::shared_ptr<HttpConnection> connection)
	{
		nlohmann::json jsonData = {};
		jsonData["name"] = "HZ";
		/*nlohmann::json jsonData = {};
		for (const auto& pair : connection->m_getParameters)
		{
			jsonData[pair.first] = pair.second;
		}
		auto now =std::chrono::system_clock::now();
		auto timePoint = std::chrono::floor<std::chrono::milliseconds>(now);
		auto localTime = std::chrono::current_zone()->to_local(timePoint);
		std::string localTimeString = std::format("{:%Y-%m-%d %H:%M:%S}", localTime);*/

		connection->m_response.get().set(boost::beast::http::field::content_type, "text/json");
		//connection->m_response.get().set(boost::beast::http::field::date, localTimeString);
		connection->m_response.get().set(boost::beast::http::field::server, BOOST_BEAST_VERSION_STRING);
		connection->m_response.get().result(boost::beast::http::status::ok);
		connection->m_response.get().keep_alive(connection->m_request.keep_alive());
		connection->m_response.get().version(connection->m_request.get().version());
		boost::beast::ostream(connection->m_response.get().body()) << jsonData.dump();
	});
	RegisterPost("/post_info", [](std::shared_ptr<HttpConnection> connection)
	{
		std::cout << "post_info" << std::endl;
		try
		{
			std::string bodyString = boost::beast::buffers_to_string(connection->m_request.get().body().data());
			std::cout << "bodyString is: " << bodyString << std::endl;
 			nlohmann::json jsonData = nlohmann::json::parse(bodyString);
			
			auto now = std::chrono::system_clock::now();
			auto timePoint = std::chrono::floor<std::chrono::milliseconds>(now);
			auto localTime = std::chrono::current_zone()->to_local(timePoint);
			std::string localTimeString = std::format("{:%Y-%m-%d %H:%M:%S}", localTime);

			connection->m_response.get().set(boost::beast::http::field::content_type, "text/json");
			connection->m_response.get().set(boost::beast::http::field::date, localTimeString);
			connection->m_response.get().set(boost::beast::http::field::server, BOOST_BEAST_VERSION_STRING);
			connection->m_response.get().result(boost::beast::http::status::ok);
			connection->m_response.get().keep_alive(connection->m_request.keep_alive());
			boost::beast::ostream(connection->m_response.get().body()) << jsonData.dump();
		}
		catch (const nlohmann::json::parse_error& e)
		{
			std::cout << "json parse error is: " << e.what() << std::endl;
		}
	});
}
