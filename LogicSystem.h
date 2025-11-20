#pragma once
#include "Singleton.h"
#include "HttpConnection.h"
#include <functional>
#include <map>

using HttpHandler = std::function<void(std::shared_ptr<HttpConnection> connection)>;

class LogicSystem : public Singleton<LogicSystem>
{
	friend class Singleton<LogicSystem>;
public:
	~LogicSystem();
public:
	bool HandleGetRequest(std::string url, std::shared_ptr<HttpConnection> connection);
	bool HandlePostRequest(std::string url, std::shared_ptr<HttpConnection> connection);
	void RegisterGet(std::string url, HttpHandler);
	void RegisterPost(std::string url, HttpHandler);
private:
	LogicSystem();
private:
	std::map<std::string, HttpHandler> m_getHandlers;
	std::map<std::string, HttpHandler> m_postHandlers;
};

