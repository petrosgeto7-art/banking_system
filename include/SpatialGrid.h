/*
 * SpatialGrid.h — Uniform Spatial Partitioning Grid
 * ====================================================
 * Divides 2D space into fixed-size cells for O(1) neighbor lookup.
 *
 * Without spatial grid: collision detection is O(n^2) — every pair.
 * With spatial grid:    only check particles in same/adjacent cells → ~O(n).
 *
 * Algorithm:
 *   1. Divide area into cells of GRID_CELL_SIZE pixels.
 *   2. Each frame: clear grid, insert all particles by position.
 *   3. Neighbor query: check 3x3 block of cells around query point.
 *
 * Why grid over quadtree?
 *   - Simpler to implement and debug
 *   - O(1) rebuild per particle vs O(log n) for tree insertion
 *   - Ideal for uniform particle distributions
 *   - Quadtree better for highly clustered distributions
 */
#ifndef SPATIAL_GRID_H
#define SPATIAL_GRID_H

#include "Vector2D.h"
#include "Config.h"
#include <vector>

class Particle;

class SpatialGrid {
private:
    int cellSize_;
    int cols_, rows_;
    std::vector<std::vector<std::vector<Particle*>>> cells_;
    int count_;

    /** Convert world coords to grid cell index. O(1). */
    void cellIndex(float x, float y, int& row, int& col) const {
        col = std::max(0, std::min(cols_ - 1, (int)(x / cellSize_)));
        row = std::max(0, std::min(rows_ - 1, (int)(y / cellSize_)));
    }

public:
    SpatialGrid(int width, int height, int cellSize = Config::GRID_CELL_SIZE)
        : cellSize_(cellSize), count_(0) {
        cols_ = std::max(1, width / cellSize + 1);
        rows_ = std::max(1, height / cellSize + 1);
        cells_.resize(rows_, std::vector<std::vector<Particle*>>(cols_));
    }

    /** Insert particle into appropriate cell. O(1). */
    void insert(Particle* p);

    /** Clear all cells for rebuild. O(rows * cols). */
    void clear() {
        for (auto& row : cells_)
            for (auto& cell : row)
                cell.clear();
        count_ = 0;
    }

    /**
     * Find all particles within radius of position.
     * Checks 3x3 cell neighborhood.
     * O(k) where k = particles in nearby cells.
     */
    std::vector<Particle*> queryNeighbors(const Vector2D& pos, float radius) const;

    int getCount() const { return count_; }
    int getCols() const { return cols_; }
    int getRows() const { return rows_; }
    int getCellSize() const { return cellSize_; }
};

#endif
