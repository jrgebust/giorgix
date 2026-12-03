#pragma once

#include <array>
#include <cstddef>

#include "square.h"
#include "piece.h"

#include "constants.h"

class HistoryTable {
private:
    static constexpr std::size_t COLORS = 2;
    static constexpr std::size_t SQUARES = 64;

    std::array<
        std::array<std::array<int, SQUARES>, SQUARES>,
        COLORS
    > entries{};

public:
    int& at(int color, int from, int to) {
        return entries[color][from][to];
    }

    int at(int color, int from, int to) const {
        return entries[color][from][to];
    }

    int& at(Square* from, Square* to) {
        const int color = from->getPiece()->getColor() == COLOR_BLACK ? 1 : 0;

        return at(color, from->getY() * MAX_WIDTH + from->getX(), to->getY() * MAX_WIDTH + to->getX());
    }

    void clear() {
        entries = {};
    }
};
