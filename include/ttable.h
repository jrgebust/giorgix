
// Copyright (C) 2011-2026 Jorge Bustamante
// SPDX-License-Identifier: GPL-3.0-only

#ifndef TTABLE_H
#define TTABLE_H

#include <array>
#include <vector>
#include <cstdint>
#include <cstddef>

enum class TTFlag : uint8_t {
	INVALID = 0,
	EXACT,
	LOWER_BOUND,
	UPPER_BOUND
};

struct transTableEntry {
	uint64_t key = 0;
	int32_t eval = 0;
	uint16_t bestMove = 0;
	uint8_t depth = 0;
	TTFlag flag = TTFlag::INVALID;

	bool isValid() const {
		return flag != TTFlag::INVALID;
	}

	bool canCutoff(int searchDepth, int alpha, int beta) const {
		if (!isValid() || depth < searchDepth)
			return false;

		switch (flag) {
            case TTFlag::EXACT:
                return true;

            case TTFlag::LOWER_BOUND:
                return eval >= beta;

            case TTFlag::UPPER_BOUND:
                return eval <= alpha;

            default:
                return false;
        }
    }

    bool canReplace(const transTableEntry& other) const {
        if (!isValid())
            return true;

        if (other.depth != depth)
            return other.depth > depth;

        return other.flag == TTFlag::EXACT ||
               flag != TTFlag::EXACT;
    }

    int replacementPriority() const {
        return depth * 2 + (flag == TTFlag::EXACT ? 1 : 0);
    }

    static TTFlag calculateFlag(int eval, int alpha, int beta) {
        if (eval <= alpha)
            return TTFlag::UPPER_BOUND;

        if (eval >= beta)
            return TTFlag::LOWER_BOUND;

        return TTFlag::EXACT;
    }
};

static_assert(sizeof(transTableEntry) == 16);

class TranspositionTable {
private:
    static constexpr std::size_t ENTRIES_PER_BUCKET = 4;

    struct alignas(64) TTBucket {
        std::array<transTableEntry, ENTRIES_PER_BUCKET> entries{};
    };

    static_assert(sizeof(TTBucket) == 64);

    std::vector<TTBucket> buckets;
    std::size_t bucketMask = 0;
    std::size_t occupiedEntries = 0;

public:
    explicit TranspositionTable(std::size_t sizeMB = 64);

    void resize(std::size_t sizeMB);
    void clear();

    const transTableEntry* probe(uint64_t key) const;
    void store(const transTableEntry& newEntry);

    std::size_t size() const;
    std::size_t capacity() const;
    std::size_t memoryBytes() const;
    double occupancy() const;
};

#endif
