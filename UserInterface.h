/**
 * @file UserInterface.h
 * @author Сафронкин Денис
 * @version 1.0
 * @copyright ИБСТ ПГУ
 * @brief Разбор параметров командной строки
 */
#pragma once
#include <cstdint>
#include <string>

/**
 * @brief Параметры запуска сервера
 */
struct Params {
    std::string databaseFile;   ///< Файл базы клиентов
    std::string logFile;        ///< Файл журнала
    uint16_t    port = 33333;   ///< Порт
    bool        run  = false;   ///< Запускать сервер
};

/**
 * @brief Разбор аргументов командной строки
 */
class UserInterface {
public:
    /**
     * @brief Разбирает аргументы
     * @param argc Число аргументов
     * @param argv Массив аргументов
     * @param params Куда сохранить параметры
     * @return true, если можно запускать сервер
     * @throw InterfaceError При неверном параметре
     */
    bool parseArgs(int argc, char* argv[], Params& params);
    /**
     * @brief Выводит справку
     * @param progName Имя программы
     */
    void showHelp(const char* progName) const;
};
