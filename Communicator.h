/**
 * @file Communicator.h
 * @author Сафронкин Денис
 * @version 1.0
 * @copyright ИБСТ ПГУ
 * @brief Обмен данными по сокету
 */
#pragma once
#include <cstddef>
#include <string>

/**
 * @brief Приём и передача данных через сокет
 */
class Communicator {
public:
    /**
     * @brief Конструктор
     * @param socket Дескриптор сокета
     */
    explicit Communicator(int socket);
    /** @brief Деструктор (закрывает сокет) */
    ~Communicator();
    Communicator(const Communicator&) = delete;            ///< Копирование запрещено
    Communicator& operator=(const Communicator&) = delete; ///< Присваивание запрещено

    /**
     * @brief Принимает часть данных
     * @param buf Буфер
     * @param maxLen Размер буфера
     * @return Сколько байт принято
     * @throw NetworkError При ошибке
     */
    size_t receiveSome(void* buf, size_t maxLen);

    /**
     * @brief Принимает ровно len байт
     * @param buf Буфер
     * @param len Сколько байт нужно
     * @throw NetworkError При ошибке
     */
    void receive(void* buf, size_t len);

    /**
     * @brief Отправляет данные
     * @param buf Данные
     * @param len Размер данных
     * @throw NetworkError При ошибке
     */
    void send(const void* buf, size_t len);
    /**
     * @brief Отправляет строку
     * @param s Строка
     */
    void send(const std::string& s) { send(s.data(), s.size()); }
    /** @brief Закрывает соединение */
    void close();
private:
    int socket_; ///< Дескриптор сокета
};
