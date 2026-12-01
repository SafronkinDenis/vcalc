/**
 * @file Authenticator.h
 * @author Сафронкин Денис
 * @version 1.0
 * @copyright ИБСТ ПГУ
 * @brief Аутентификация клиентов
 */
#pragma once
#include "UserDatabase.h"
#include <string>

/**
 * @brief Проверяет клиента по хешу SHA-1
 */
class Authenticator {
public:
    /**
     * @brief Конструктор
     * @param db База клиентов
     */
    explicit Authenticator(const UserDatabase& db) : db_(db) {}

    /**
     * @brief Проверяет логин, соль и хеш
     * @param login Логин
     * @param salt16 Соль (16 символов)
     * @param hashHex Хеш SHA-1 (40 символов)
     * @return true при успехе
     * @throw AuthError При неверных данных
     */
    bool authenticate(const std::string& login, const std::string& salt16,
                      const std::string& hashHex) const;

    /**
     * @brief Считает хеш SHA-1
     * @param data Входная строка
     * @return Хеш в шестнадцатеричном виде
     */
    static std::string calculateSHA1(const std::string& data);
private:
    const UserDatabase& db_; ///< База клиентов
};
