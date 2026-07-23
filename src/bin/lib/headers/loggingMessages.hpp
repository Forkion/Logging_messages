#ifndef CLASS_LOGGINGMESSAGES
#define CLASS_LOGGINGMESSAGES

#include <fstream>
#include <mutex>
#include <optional>
#include <vector>

#include "message.hpp"

/**
 * @class loggingMessages
 * @brief Класс для ведения журнала сообщений
 * @details Представляет собой хранилище для сообщений с возможностью записи в
 * файл, загрузки из файла и потокобезопасного доступа
 */
class loggingMessages {
  std::vector<message> data;  // Вектор хранения сообщений
  std::string name;  // Имя файла журнала (без расширения)
  importance default_imp;  // Уровень важности по умолчанию
  mutable std::mutex mtx;  // Мьютекс для потокобезопасного доступа

 public:
  /**
   * @brief Конструктор с двумя аргументами
   * @param new_name Имя файла журнала (расширение .txt добавляется
   * автоматически)
   * @param new_imp Уровень важности по умолчанию
   * @throws std::invalid_argument Если имя файла пустое
   */
  loggingMessages(const std::string& new_name, const importance& new_imp = low);

  /**
   * @brief Конструктор копирования
   * @param log Имя файла журнала (расширение .txt добавляется автоматически)
   */
  loggingMessages(const loggingMessages& log);

  ~loggingMessages() = default;  // Деструктор по умолчанию

  /**
   * @brief Устанавливает значение поля имени файла журнала
   * @param new_name Новое имя файла
   */
  void set_name(const std::string& new_name) noexcept;

  /**
   * @brief Устанавливает значение поля уровня важности по умолчанию
   * @param new_imp Новый уровень важности
   */
  void set_default_imp(const importance& new_imp) noexcept;

  /**
   * @return Имя файла журнала
   */
  std::string get_name() const noexcept;

  /**
   * @return Текущий уровень важности по умолчанию
   */
  importance get_default_imp() const noexcept;

  /**
   * @brief Добавить сообщение в журнал
   * @param new_text Текст сообщения
   * @param new_imp Уровень важности (если не указан, используется default_imp)
   * @throws std::invalid_argument Если текст пустой
   * @details Если уровень важности ниже default_imp, сообщение игнорируется
   */
  void push_back(const std::string& new_text,
                 std::optional<importance> new_imp = std::nullopt);

  /**
   * @brief Добавить существующее сообщение в журнал (копирование)
   * @param new_mes Сообщение для добавления
   * @details Если уровень важности ниже default_imp, сообщение игнорируется
   */
  void push_back(const message& new_mes);

  /**
   * @brief Добавить существующее сообщение в журнал (перемещение)
   * @param new_mes Сообщение для добавления
   * @details Если уровень важности ниже default_imp, сообщение игнорируется
   */
  void push_back(message&& new_mes);

  /**
   * @brief Удалить сообщение по индексу
   * @param index Индекс сообщения для удаления
   * @throws std::out_of_range Если индекс выходит за пределы
   */
  void erase(size_t index);

  /**
   * @return Количество сообщений в журнале
   */
  std::size_t size() const;

  /**
   * @brief Доступ к сообщению по индексу
   * @param index Индекс сообщения
   * @return Ссылка на сообщение
   * @throws std::out_of_range Если индекс выходит за пределы
   */
  message& operator[](size_t index);

  /**
   * @brief Доступ к сообщению по индексу (const версия)
   * @param index Индекс сообщения
   * @return Константная ссылка на сообщение
   * @throws std::out_of_range Если индекс выходит за пределы
   */
  const message& operator[](size_t index) const;

  /**
   * @brief Сохранить все сообщения в файл
   * @throws std::runtime_error Если не удалось открыть файл
   * @details Формат: каждая запись занимает 3 строки:
   *          текст, уровень важности, время
   */
  void saveToFile();

  /**
   * @brief Загрузить сообщения из файла
   * @throws std::runtime_error Если не удалось открыть файл
   * @throws std::invalid_argument При неверном формате данных
   * @details Ожидает формат, созданный методом saveToFile()
   */
  void loadFromFile();

 private:
  /**
   * @brief Добавить сообщение (внутренний метод, без захвата мьютекса)
   * @param new_text Текст сообщения
   * @param new_imp Уровень важности
   */
  void push_back_private(const std::string& new_text,
                         std::optional<importance> new_imp = std::nullopt);

  /**
   * @brief Добавить существующее сообщение (внутренний метод, без захвата
   * мьютекса)
   * @param new_mes Сообщение для добавления
   */
  void push_back_private(const message& new_mes);

  /**
   * @brief Добавить существующее сообщение с перемещением (внутренний метод,
   * без захвата мьютекса)
   * @param new_mes Сообщение для добавления
   */
  void push_back_private(message&& new_mes);
};

#endif  // CLASS_LOGGINGMESSAGES
