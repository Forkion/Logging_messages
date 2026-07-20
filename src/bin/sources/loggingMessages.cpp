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


	LoggingMessages::LoggingMessages(const std::string& newName, const importance& newImp = low) : data(), name(newName), default_imp(newImp) {}



	void LoggingMessages::set_importance(const importance& newImp) {
		default_imp = newImp;
	}



	void LoggingMessages::push_back(const std::string& newTest, std::optional<importance> newImp = std::nullopt) {
		importance imp = newImp.value_or(default_imp);

		if(imp >= default_imp)
			data.emplace_back(newTest, imp);
	}

	void LoggingMessages::push_back(const message& newMes) {
		if(newMes.getImp() >= default_imp)
			data.emplace_back(newMes);
	}
