/**
 * @file Server.h
 * @author Сафронкин Денис
 * @version 1.0
 * @copyright ИБСТ ПГУ
 * @brief Главный модуль сервера
 */
#pragma once
#include "Authenticator.h"
#include "DataProcessor.h"
#include "Logger.h"
#include "UserDatabase.h"
#include "UserInterface.h"

/**
 * @brief Сервер: аутентификация и вычисления
 */
class Server {
public:
    /**
     * @brief Конструктор
     * @param params Параметры запуска
     * @param log Журнал
     */
    Server(const Params& params, Logger& log);
    /** @brief Деструктор (закрывает сокет) */
    ~Server();

    /**
     * @brief Запускает сервер
     * @throw NetworkError При ошибке сети
     * @throw IOError При ошибке загрузки базы
     */
    void start();
    /** @brief Останавливает сервер */
    void stop() { running_ = false; }
private:
    /**
     * @brief Принимает клиента
     * @return Дескриптор сокета или -1
     */
    int  acceptClient();
    /**
     * @brief Обрабатывает клиента
     * @param fd Дескриптор сокета клиента
     */
    void handleClient(int fd);

    Params        params_;          ///< Параметры запуска
    Logger&       log_;             ///< Журнал
    UserDatabase  db_;              ///< База клиентов
    Authenticator auth_;            ///< Аутентификация
    DataProcessor processor_;       ///< Вычислитель
    int           listenFd_ = -1;   ///< Слушающий сокет
    bool          running_  = true; ///< Сервер работает
};
