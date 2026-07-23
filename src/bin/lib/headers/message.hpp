#ifndef CLASS_MESSAGE
#define CLASS_MESSAGE

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

#include "defines.hpp"

/**
 * @class message
 * @brief Класс для хранения записи в журнале
 * @details Представляет собой простую обёртку для записи и чтения текстовых
 * данных и уровня важности сообщения
 */
class message {
  std::string text;  // Текст записи
  importance imp;    // Уровень важности записи
  std::string time;  // Время записи в строковом формате

 public:
  /**
   * @brief Конструктор с тремя аргументами
   * @param new_text Текст для записи в журнал
   * @param new_imp Уровень важности записи
   * @param new_time Время записи в строковом формате
   */
  message(std::string new_text, importance new_imp, std::string new_time);

  /**
   * @brief Конструктор с двумя аргументами и автоматической установкой времени
   * @param new_text Текст для записи в журнал
   * @param new_imp Уровень важности записи
   * @details Время устанавливается текущее на момент записи
   */
  message(std::string new_text, importance new_imp);

  /**
   * @brief Конструктор копирования
   * @param new_mes объект класса message для копирования
   */
  message(const message& new_mes);

  ~message() = default;  // Деструктор по умолчанию

  /**
   * @brief Устанавливает значение для всех полей класса
   * @param new_text Новый текст для записи в журнал
   * @param new_imp Новый уровень важности записи
   * @details Новое время устанавливается текущее на момент вызова
   */
  void setValue(std::string new_text, importance new_imp);

  /**
   * @brief Устанавливает значение для поля текста записи
   * @param new_text Новый текст для записи в журнал
   * @details Устанавливает только текст
   */
  void setText(std::string new_text);

  /**
   * @brief Устанавливает значение для поля уровня важности записи
   * @param new_imp Новый уровень важности записи
   * @details Устанавливает только уровень важности
   */
  void setImp(importance new_imp) noexcept;

  /**
   * @brief Устанавливает значение для поля времени записи текста
   * @param new_time Новое время записи в строковом формате
   * @details Устанавливает только время
   */
  void setTime(std::string new_time);

  /**
   * @brief Устанавливает значение для поля времени записи текста
   * @param local_time Новое время записи в формате tm
   * @details Устанавливает только время
   */
  void setTime(tm* local_time);

  /**
   * @brief Устанавливает значение для поля времени записи текста
   * @param new_time Новое время записи в формате
   * std::chrono::system_clock::time_point
   * @details Устанавливает только время
   */
  void setTime(std::chrono::system_clock::time_point new_time);

  /**
   * @return Текст записи
   */
  std::string getText() const noexcept;

  /**
   * @return Уровень важности записи
   */
  importance getImp() const noexcept;

  /**
   * @return Время записи текста в строковом формате
   */
  std::string getTimeString() const noexcept;

  /**
   * @return Время записи текста в формате tm
   */
  tm getTimeTM() const noexcept;

  /**
   * @return Время записи текста в формате std::chrono::system_clock::time_point
   */
  std::chrono::system_clock::time_point getTimeChrono() const noexcept;

  /**
   * @brief Оператор присваивания копированием
   * @param new_mes Ссылка на объект класса message
   * @return Ссылку на текущий объект, которому присваивается значение
   */
  message& operator=(const message& new_mes) noexcept;

  /**
   * @brief Оператор сравнения
   * @param new_mes Ссылка на объект класса message
   * @return Результат сравнения (true - если объекты равны, false - если
   * объекты не равны)
   * @details Объекты равны, если равны каждое из их полей соответственно
   */
  bool operator==(const message& new_mes) const noexcept;
};

#endif  // CLASS_MESSAGE
