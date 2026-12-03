#include "ttable.h"

#include <algorithm>
#include <bit>

TranspositionTable::TranspositionTable(std::size_t sizeMB) {
    resize(sizeMB);
}

void TranspositionTable::resize(std::size_t sizeMB) {
    const std::size_t bytes =
        sizeMB * 1024ULL * 1024ULL;

    const std::size_t bucketCount = std::bit_floor(
        std::max<std::size_t>(1, bytes / sizeof(TTBucket))
    );

    buckets = std::vector<TTBucket>(bucketCount);

    bucketMask = bucketCount - 1;
    occupiedEntries = 0;
}

void TranspositionTable::clear() {
    std::fill(buckets.begin(), buckets.end(), TTBucket{});

    occupiedEntries = 0;
}

const transTableEntry* TranspositionTable::probe(uint64_t key) const {
    const auto& bucket = buckets[key & bucketMask];

    for (const auto& entry : bucket.entries) {
        if (entry.isValid() && entry.key == key)
            return &entry;
    }

    return nullptr;
}

void TranspositionTable::store(const transTableEntry& newEntry) {
    if (!newEntry.isValid())
        return;

    auto& bucket = buckets[newEntry.key & bucketMask];

    transTableEntry* empty = nullptr;
    transTableEntry* victim = nullptr;

    for (auto& entry : bucket.entries) {

        // Existing entry for the same position
        if (entry.isValid() && entry.key == newEntry.key) {
            if (entry.canReplace(newEntry))
                entry = newEntry;

            return;
        }

        // Remember the first available slot
        if (!entry.isValid()) {
            if (!empty)
                empty = &entry;

            continue;
        }

        // Select the least valuable entry
        if (!victim ||
            entry.replacementPriority() <
            victim->replacementPriority()) {

            victim = &entry;
        }
    }

    // Insert into an available slot
    if (empty) {
        *empty = newEntry;
        occupiedEntries++;
        return;
    }

    // Bucket is full: replace the least valuable entry
    *victim = newEntry;
}

std::size_t TranspositionTable::size() const {
    return occupiedEntries;
}

std::size_t TranspositionTable::capacity() const {
    return buckets.size() * ENTRIES_PER_BUCKET;
}

std::size_t TranspositionTable::memoryBytes() const {
    return buckets.size() * sizeof(TTBucket);
}

double TranspositionTable::occupancy() const {
    return 100.0 * size() / capacity();
}
