/**
 * @file Logger.h
 * @author Сафронкин Денис
 * @version 1.0
 * @copyright ИБСТ ПГУ
 * @brief Журнал работы сервера
 */
#pragma once
#include <string>

/**
 * @brief Пишет сообщения и ошибки в файл
 */
class Logger {
public:
    /**
     * @brief Конструктор
     * @param filename Имя файла журнала
     */
    explicit Logger(std::string filename);

    /**
     * @brief Записывает ошибку
     * @param message Текст
     * @param critical Критичная ошибка или нет
     */
    void logError(const std::string& message, bool critical = false);

    /**
     * @brief Записывает сообщение (INFO)
     * @param message Текст
     */
    void log(const std::string& message);
private:
    /**
     * @brief Пишет строку в файл
     * @param level Уровень (INFO/ERROR/CRITICAL)
     * @param message Текст
     */
    void write(const std::string& level, const std::string& message);
    std::string filename_; ///< Имя файла журнала
};
