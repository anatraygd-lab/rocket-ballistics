#include <cmath>
#include <iomanip>
#include <iostream>
#include <clocale>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
constexpr double kGravity = 9.8; // Ускорение свободного падения, м/с^2

// Читает одно вещественное число и отклоняет пустой ввод, лишние символы,
// NaN и бесконечность.
bool readFiniteNumber(const std::string& prompt, double& value) {
    std::cout << prompt;

    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\n[ОШИБКА] Не удалось прочитать ввод.\n";
        return false;
    }

    std::istringstream input(line);
    input >> std::ws;

    if (!(input >> value)) {
        std::cout << "[ОШИБКА] Введите одно числовое значение.\n";
        return false;
    }

    input >> std::ws;
    if (!input.eof()) {
        std::cout << "[ОШИБКА] После числа обнаружены лишние символы.\n";
        return false;
    }

    if (!std::isfinite(value)) {
        std::cout << "[ОШИБКА] Значение должно быть конечным числом.\n";
        return false;
    }

    return true;
}
} // namespace

int main() {
#ifdef _WIN32
    // Включаем UTF-8 для корректного отображения русского текста в консоли Windows.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::setlocale(LC_ALL, "");

    std::cout << "=== РАКЕТНАЯ БАЛЛИСТИКА ===\n";
    std::cout << "Расчет высоты вертикально запущенного снаряда\n";
    std::cout << "Модель: сопротивление воздуха не учитывается; начальная высота равна 0.\n";
    std::cout << "Ускорение свободного падения: " << kGravity << " м/с^2\n\n";

    double initialVelocity = 0.0;
    double elapsedTime = 0.0;

    // 1. Ввод исходных данных.
    if (!readFiniteNumber("Введите начальную скорость (м/с): ", initialVelocity)) {
        return 1;
    }

    if (!readFiniteNumber("Введите время после запуска (с): ", elapsedTime)) {
        return 1;
    }

    // 2. Проверка физических ограничений входных данных.
    if (initialVelocity <= 0.0) {
        std::cout << "\n[ОШИБКА] Начальная скорость должна быть больше нуля.\n";
        return 1;
    }

    if (elapsedTime < 0.0) {
        std::cout << "\n[ОШИБКА] Время полета не может быть отрицательным.\n";
        return 1;
    }

    // Для вертикального движения без сопротивления воздуха:
    // T = 2 * v0 / g — время возвращения на начальный уровень.
    const double totalFlightTime = initialVelocity / (kGravity / 2.0);
    if (!std::isfinite(totalFlightTime)) {
        std::cout << "\n[ОШИБКА] Слишком большое значение начальной скорости.\n";
        return 1;
    }

    if (elapsedTime > totalFlightTime) {
        std::cout << "\n[ОШИБКА] Время превышает полный расчетный полет ("
                  << std::fixed << std::setprecision(2) << totalFlightTime
                  << " с). Введите время в диапазоне от 0 до полного времени полета.\n";
        return 1;
    }

    // 3. Расчет высоты: h(t) = v0 * t - (g * t^2) / 2.
    const double height =
        elapsedTime * (initialVelocity - (kGravity * elapsedTime) / 2.0);

    if (!std::isfinite(height)) {
        std::cout << "\n[ОШИБКА] Результат вышел за пределы числового диапазона.\n";
        return 1;
    }

    // В допустимом интервале высота математически неотрицательна.
    // Отрицательное значение на границе может возникнуть из-за округления.
    const double correctedHeight = (height < 0.0) ? 0.0 : height;

    // 4. Вывод форматированного результата.
    std::cout << "\n--- РЕЗУЛЬТАТ РАСЧЕТА ---\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Начальная скорость: " << initialVelocity << " м/с\n";
    std::cout << "Время после запуска: " << elapsedTime << " с\n";
    std::cout << "Расчетное полное время полета: " << totalFlightTime << " с\n";
    std::cout << "Текущая высота снаряда: " << correctedHeight << " м\n";

    const double timeToMaximumHeight = initialVelocity / kGravity;
    const double phaseTolerance =
        (timeToMaximumHeight > 1.0 ? timeToMaximumHeight : 1.0) * 1e-9;

    if (elapsedTime < timeToMaximumHeight - phaseTolerance) {
        std::cout << "Состояние движения: подъем.\n";
    } else if (elapsedTime > timeToMaximumHeight + phaseTolerance) {
        std::cout << "Состояние движения: снижение.\n";
    } else {
        std::cout << "Состояние движения: максимальная высота.\n";
    }

    return 0;
}
