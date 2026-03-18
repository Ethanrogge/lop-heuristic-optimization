/*  Heuristic Optimization assignment, 2015.
    Adapted by Jérémie Dubois-Lacoste from the ILSLOP implementation
    of Tommaso Schiavinotto:
    ---
    ILSLOP Iterated Local Search Algorithm for Linear Ordering Problem
    Copyright (C) 2004  Tommaso Schiavinotto (tommaso.schiavinotto@gmail.com)

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#ifndef _LO_H_
#define _LO_H_

#include <vector>

extern long int **CostMat;

long long int computeCost ( long int *lo );
void createRandomSolution(long int *s);

void createCWSolution(long int *s);

long long delta_exchange(long int *p, int i, int j);
long long delta_insert(long int *p, int i , int j);
long long delta_transpose(long int *p, int i);

void apply_exchange(long int *p, int i, int j);
void apply_insert(long int* p, int i, int j);

enum Neighborhood { TRANSPOSE = 0, EXCHANGE = 1, INSERT = 2};
enum PivotRule {FIRST_IMPROVEMENT = 0, BEST_IMPROVEMENT = 1};

long long localSearch(long int *p, Neighborhood nb, PivotRule rule, long long cost);
long long localSearch(long int *p, Neighborhood nb, PivotRule rule);

long long VND(long int *p, std::vector<Neighborhood> order);

#endif
