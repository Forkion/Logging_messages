#ifndef CLASS_LOGGINMESSAGES
#define CLASS_LOGGINMESSAGES

#include <vector>
#include <optional>
#include "message.hpp"

class LoggingMessages{
	std::vector<message> data;
	std::string name;
	importance default_imp;

public:
	LoggingMessages(const std::string& newName, const importance& newImp = low);
	~LoggingMessages() = default;

	void set_importance(const importance& newImp) noexcept;

	void push_back(const std::string& newText, std::optional<importance> newImp = std::nullopt);
	void push_back(const message& newText);
	void push_back(message&& new_mes);
};

#endif  // CLASS_LOGGINMESSAGES
