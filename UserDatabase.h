/**
 * @file UserDatabase.h
 * @author Сафронкин Денис
 * @version 1.0
 * @copyright ИБСТ ПГУ
 * @brief База клиентов (логин:пароль)
 */
#pragma once
#include <map>
#include <string>

/**
 * @brief Хранит и ищет пары логин:пароль
 */
class UserDatabase {
public:
    /**
     * @brief Загружает базу из файла
     * @param filename Имя файла
     * @return true при успехе
     * @throw IOError Если файл не открылся
     */
    bool load(const std::string& filename);

    /**
     * @brief Ищет пароль по логину
     * @param login Логин
     * @param password Куда сохранить пароль
     * @return true, если пользователь найден
     */
    bool findUser(const std::string& login, std::string& password) const;
private:
    std::map<std::string, std::string> users_; ///< Пары логин:пароль
};
