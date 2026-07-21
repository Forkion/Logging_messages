#include "../headers/loggingMessages.hpp"

// 1 Библиотека должна быть динамической.
// 2 Библиотека при инициализации должна принимать следующие параметры:
//    a. Имя файла журнала.
//    b. Уровень важности сообщения по умолчанию. Сообщения с уровнем ниже заданного не должны записываться в
//   	 журнал. Уровень рекомендуется задавать с помощью перечисления с понятными именами. Достаточно трех
//   	 уровней важности.
// 3 В журнале должны быть сохранена следующая информация:
//    a. Текст сообщения.
//    b. Уровень важности.
//    c. Время получения сообщения.
// 4 После инициализации должна быть возможность менять уровень важности сообщений по умолчанию.


	LoggingMessages::LoggingMessages(const std::string& new_name, const importance& new_imp) : data(), name(new_name), default_imp(new_imp) {
		if(new_name.empty())
			throw std::invalid_argument("Can't create LoggingMessages: string is empty");
	}



	void LoggingMessages::set_importance(const importance& new_imp) noexcept{
		default_imp = new_imp;
	}



	void LoggingMessages::push_back(const std::string& new_text, std::optional<importance> new_imp) {
		if(new_text.empty())
			return;

		importance imp = new_imp.value_or(default_imp);

		if(imp >= default_imp)
			data.emplace_back(new_text, imp);
	}

	void LoggingMessages::push_back(const message& new_mes) {
		if(new_mes.getImp() >= default_imp)
			data.push_back(new_mes);
	}

	void LoggingMessages::push_back(message&& new_mes) {
		if(new_mes.getImp() >= default_imp)
			data.push_back(std::move(new_mes));
	}
