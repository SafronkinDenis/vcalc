/**
 * @file DataProcessor.h
 * @author Сафронкин Денис
 * @version 1.0
 * @copyright ИБСТ ПГУ
 * @brief Вычисление суммы квадратов
 */
#pragma once
#include <cstdint>
#include <vector>

/**
 * @brief Считает сумму квадратов элементов вектора
 */
class DataProcessor {
public:
    /**
     * @brief Сумма квадратов
     * @param v Вектор чисел
     * @return Сумма квадратов (0 для пустого вектора)
     */
    uint32_t calculateSumOfSquares(const std::vector<uint32_t>& v) const;
};
