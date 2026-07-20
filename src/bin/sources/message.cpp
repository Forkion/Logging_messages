#include "../headers/message.hpp"

	message::message(std::string new_text, importance new_imp) : text(new_text), imp(new_imp) {
		setTime(std::chrono::system_clock::now());
	}

	message::message(const message& newMes) : text(newMes.getText()), imp(newMes.getImp()), time(newMes.getTimeString()) {}



	void message::setValue(std::string new_text, importance new_imp){
		setText(new_text);
		setImp(new_imp);
		setTime(std::chrono::system_clock::now());
	}

	void message::setText(std::string new_text) {
		text = new_text;
	}

	void message::setImp(importance new_imp) {
		imp = new_imp;
	}

	void message::setTime(std::string new_time) {
		time = new_time;
	}

	void message::setTime(tm* local_time) {
		std::stringstream ss;
		ss << std::put_time(local_time, "%Y-%m-%d %H-%M-%S");
		time = ss.str();
	}

	void message::setTime(std::chrono::system_clock::time_point new_time) {
		using namespace std::chrono;
		time_t new_time_t = duration_cast<seconds>(new_time.time_since_epoch()).count();
		tm* local_time = localtime(&new_time_t);
		setTime(local_time);
	}

	std::string message::getText() const{
		return text;
	}

	importance message::getImp() const{
		return imp;
	}

	std::string message::getTimeString() const{
		return time;
	}

	tm message::getTimeTM() const{
		std::stringstream ss(time);
		tm local_time;
		ss >> std::get_time(&local_time, "%Y-%m-%d %H-%M-%S");

		return local_time;
	}

	std::chrono::system_clock::time_point message::getTimeChrono() const{
		tm local_time = getTimeTM();

		return std::chrono::system_clock::from_time_t(std::mktime(&local_time));
	}



	message& message::operator=(const message& new_mes) {
		text = new_mes.getText();
		imp = new_mes.getImp();
		time = new_mes.getTimeString();

		return *this;
	}
