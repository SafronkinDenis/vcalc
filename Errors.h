/**
 * @file Errors.h
 * @author Сафронкин Денис
 * @version 1.0
 * @copyright ИБСТ ПГУ
 * @brief Исключения проекта
 */
#pragma once
#include <exception>
#include <string>

/**
 * @brief Базовое исключение проекта
 */
class ProgramError : public std::exception {
public:
    /**
     * @brief Конструктор
     * @param message Текст ошибки
     * @param critical Критичность ошибки
     */
    explicit ProgramError(std::string message, bool critical = false)
        : message_(std::move(message)), critical_(critical) {}
    /**
     * @brief Текст ошибки
     * @return Строка с описанием
     */
    const char* what() const noexcept override { return message_.c_str(); }
    /**
     * @brief Проверка критичности
     * @return true, если ошибка критическая
     */
    bool isCritical() const noexcept { return critical_; }
private:
    std::string message_; ///< Текст ошибки
    bool critical_;       ///< Критичность
};

/** @brief Ошибка работы с файлами */
class IOError : public ProgramError { public: using ProgramError::ProgramError; };

/** @brief Ошибка параметров командной строки */
class InterfaceError : public ProgramError { public: using ProgramError::ProgramError; };

/** @brief Сетевая ошибка */
class NetworkError : public ProgramError { public: using ProgramError::ProgramError; };

/** @brief Ошибка аутентификации */
class AuthError : public ProgramError { public: using ProgramError::ProgramError; };
