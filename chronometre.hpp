#pragma once
#include <chrono>
#include <iostream>
#include <string>
#include <utility>

// Affiche la durée écoulée à la destruction
class Chronometre {
public:
    explicit Chronometre(std::string nom) : nom_{std::move(nom)} {}
    ~Chronometre() {
        const std::chrono::duration<double, std::milli> d =
            std::chrono::steady_clock::now() - debut_;
        std::cout << nom_ << " : " << d.count() << " ms\n";
    }
    Chronometre(const Chronometre&) = delete;
    Chronometre& operator=(const Chronometre&) = delete;
private:
    std::string nom_;
    std::chrono::steady_clock::time_point debut_{std::chrono::steady_clock::now()};
};
