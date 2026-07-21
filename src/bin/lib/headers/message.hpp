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
	message(const message& new_mes);
	~message() = default;

	void setValue(std::string new_text, importance new_imp);
	void setText(std::string new_text);
	void setImp(importance new_imp) noexcept;
	void setTime(std::string new_time);
	void setTime(tm* local_time);
	void setTime(std::chrono::system_clock::time_point new_time);

	std::string getText() const noexcept;
	importance getImp() const noexcept;
	std::string getTimeString() const noexcept;
	tm getTimeTM() const noexcept;
	std::chrono::system_clock::time_point getTimeChrono() const noexcept;

	// bool empty() const noexcept;

	message& operator=(const message& new_mes) noexcept;
	bool operator==(const message& new_mes) const noexcept;
};

#endif  // CLASS_MESSAGE
