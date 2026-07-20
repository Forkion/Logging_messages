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
	LoggingMessages(const std::string& newName, const importance& newImp);

	void set_importance(const importance& newImp);

	void push_back(const std::string& newTest, std::optional<importance> newImp = std::nullopt);
	void push_back(const message& newTest);
};

#endif  // CLASS_LOGGINMESSAGES
