#ifndef CLASS_MESSAGE
#define CLASS_MESSAGE

#include <string>
#include <sstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include "defines.hpp"

class message{
	std::string text;
	importance imp;
	std::string time;

public:
	message(std::string new_text, importance new_imp);
	message(const message& newMes);

	void setValue(std::string new_text, importance new_imp);
	void setText(std::string new_text);
	void setImp(importance new_imp);
	void setTime(std::string new_time);
	void setTime(tm* local_time);
	void setTime(std::chrono::system_clock::time_point new_time);

	std::string getText() const;
	importance getImp() const;
	std::string getTimeString() const;
	std::chrono::system_clock::time_point getTimeChrono() const;
	tm getTimeTM() const;

	message& operator=(const message& new_mes);
};

#endif  // CLASS_MESSAGE
