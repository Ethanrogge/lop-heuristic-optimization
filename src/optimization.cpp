/*  Heuristic Optimization assignment, 2015.
    Adapted by Jérémie Dubois-Lacoste from the ILSLOP implementation
    of Tommaso Schiavinotto:
    ---
    ILSLOP Iterated Lcaol Search Algorithm for Linear Ordering Problem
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

#include <stdio.h>
#include <stdlib.h>
#include <values.h>
#include <vector>
#include <algorithm>
#include <limits.h>

#include "optimization.h" 
#include "instance.h"
#include "utilities.h"

#ifdef __MINGW32__
#include <float.h>
#define MAX_FLOAT FLT_MAX
#else
#define MAX_FLOAT MAXFLOAT
#endif


long int **CostMat;


long long int computeCost (long int *s ){
    int h,k;
    long long int sum;
    
    /* Diagonal value are not considered */
    for (sum = 0, h = 0; h < PSize; h++ ) 
	for ( k = h + 1; k < PSize; k++ )
	    sum += CostMat[s[h]][s[k]];
    return(sum);
}


void createRandomSolution(long int *s){
    int j; 
    long int *random;

    random = generate_random_vector(PSize);
    for ( j = 0 ; j < PSize ; j++ ) {
      s[j] = random[j];
    }
    free ( random );
}

void createCWSolution(long int *s){
    std::vector<std::pair<long long, int>> scores(PSize);

    for (int i = 0; i < PSize; i++){
        long long out = 0, in = 0;
        for (int j = 0; j < PSize; j++){
            out += CostMat[i][j];
            in += CostMat[j][i];
        }
        scores[i] = std::make_pair(out-in, i);
    }

    std::sort(scores.begin(), scores.end(), [](auto &a, auto &b) {return a.first > b.first; });
    for (int i = 0; i < PSize; i++){
        s[i] = scores[i].second;
    }
}

long long deltaExchange(long int *p, int i, int j){
    long long delta = 0;

    int pi = p[i];
    int pj = p[j];

    long int *row_pi = CostMat[pi];
    long int *row_pj = CostMat[pj];

    delta += row_pj[pi] - row_pi[pj];

    for(int k=i+1;k<j;k++){
        int pk = p[k];
        long int *row_pk = CostMat[pk];

        delta += row_pj[pk] + row_pk[pi] - row_pi[pk] - row_pk[pj];
    }
    return delta;
}

long long deltaTranspose(long int *p, int i){
    int a = p[i];
    int b = p[i+1];

    return CostMat[b][a] - CostMat[a][b];
}

long long deltaInsert(long int *p, int i, int j){
    long long delta = 0;

    int pi = p[i];
    long int *row_pi = CostMat[pi];

    if(i < j){
        for(int k=i+1;k<=j;k++){
            int pk = p[k];
            long int *row_pk = CostMat[pk];
            delta += row_pk[pi] - row_pi[pk];
        }
    }
    else{
        for(int k=j;k<i;k++){
            int pk = p[k];
            long int *row_pk = CostMat[pk];
            delta += row_pi[pk] - row_pk[pi];
        }
    }

    return delta;
}

void applyTranspose(long int *p,int i){
    std::swap(p[i],p[i+1]);
}

void applyExchange(long int *p,int i,int j){
    std::swap(p[i],p[j]);
}

void applyInsert(long int *p,int i,int j){
    int v = p[i];

    if(i < j){
        for(int k=i;k<j;k++)
            p[k] = p[k+1];
    }
    else{
        for(int k=i;k>j;k--)
            p[k] = p[k-1];
    }

    p[j] = v;
}

long long localSearch(long int *p,Neighborhood nb,PivotRule rule, long long cost){
    
    int start = 0;
    bool improved = true;

    while(improved){
        improved = false;

        long long bestDelta = 0;
        int bi=-1,bj=-1;

        for(int ii=0;ii<PSize;ii++){
            int i = (start + ii) % PSize;
            if(nb == TRANSPOSE){
                int j = i+1;
                if (j>= PSize) continue;

                long long delta = deltaTranspose(p,i);
                if(delta > 0){
                    if(rule==FIRST_IMPROVEMENT){
                        applyTranspose(p,i);
                        cost += delta;
                        improved = true;
                        start = i;
                        goto nextIteration;
                    }
                    if(delta > bestDelta){
                        bestDelta = delta;
                        bi = i;
                        bj = j;
                    }
                }
            }
            else{
                for(int j=i+1;j<PSize;j++){
                    long long delta = 0;

                    if(nb==EXCHANGE) delta = deltaExchange(p,i,j);
                    else if(nb==INSERT) delta = deltaInsert(p,i,j);

                    if(delta>0){
                        if(rule==FIRST_IMPROVEMENT){
                            if(nb==EXCHANGE) applyExchange(p,i,j);
                            if(nb==INSERT) applyInsert(p,i,j);

                            cost += delta;
                            improved = true;
                            start = i;
                            goto nextIteration;
                        }

                        if(delta > bestDelta){
                        bestDelta = delta;
                        bi = i;
                        bj = j;
                        }
                    }
                }
            }
        }
        if(rule==BEST_IMPROVEMENT && bestDelta>0){

            if(nb==TRANSPOSE) applyTranspose(p,bi);
            if(nb==EXCHANGE) applyExchange(p,bi,bj);
            if(nb==INSERT) applyInsert(p,bi,bj);

            cost += bestDelta;
            improved=true;
            start = bi;
        }

        nextIteration:;
    }

    return cost;
}

long long localSearch(long int *p, Neighborhood nb, PivotRule rule){
    long long cost = computeCost(p);
    return localSearch(p, nb, rule, cost);
}

long long VND(long int *p, std::vector<Neighborhood> order){
    long long cost = computeCost(p);
    size_t k = 0;
    while(k < order.size()){
        long long newCost = localSearch(p, order[k], FIRST_IMPROVEMENT, cost);
        if (newCost > cost){
            cost = newCost;
            k = 0;
        }
        else{
            k++;
        }
    }
    return cost;
}

