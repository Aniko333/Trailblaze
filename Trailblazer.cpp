/******************************************************************************
 * File: Trailblazer.cpp
 *
 * Implementation of the graph algorithms that comprise the Trailblazer
 * assignment.
 */

#include "Trailblazer.h"
#include "TrailblazerGraphics.h"
#include "TrailblazerTypes.h"
#include "TrailblazerPQueue.h"
#include "random.h"
using namespace std;

/* Function: shortestPath
 * 
 * Finds the shortest path between the locations given by start and end in the
 * specified world.	 The cost of moving from one edge to the next is specified
 * by the given cost function.	The resulting path is then returned as a
 * Vector<Loc> containing the locations to visit in the order in which they
 * would be visited.	If no path is found, this function should report an
 * error.
 *
 * In Part Two of this assignment, you will need to add an additional parameter
 * to this function that represents the heuristic to use while performing the
 * search.  Make sure to update both this implementation prototype and the
 * function prototype in Trailblazer.h.
 */






Vector<Loc>
shortestPath(Loc start,
             Loc end,
             Grid<double>& world,
             double costFn(Loc from, Loc to, Grid<double>& world),
             double heuristic(Loc start, Loc end, Grid<double>& world)) {
	// TODO: Fill this in!
    Map<Loc, Color> colors; // map to know colour of each cell
    Map<Loc, double> distancecost; // map to know how much it costs to get in one point
    TrailblazerPQueue<Loc> pq; // priority queue
    Map<Loc,Loc> parents; // map which contains locations and its parents
    
    
    for(int i =0; i<world.nRows ; i++){ // give default colors as gray
        for(int j =0; j<world.nCols; j++){
            Loc curr = makeLoc(i , j);
            colors[curr] = GRAY;
        }
    }
    colors[start] = YELLOW ; // first cell is yellow
    colorCell(world, start, YELLOW);
    distancecost[start] = 0;

    pq.enqueue(start, heuristic(start, end,world)); // A*
    
    
    while(!pq.isEmpty()){ // main loop
       Loc curr = pq.dequeueMin();
        colors[curr] = GREEN ;
        colorCell(world, curr, GREEN);
        if(curr == end) break; // if we already reached the destination place
        
        for(int i =-1; i<=1; i++){// search in 8 diff directions
            for(int j =-1; j<=1; j++){
                Loc v = makeLoc(curr.row + i, curr.col + j);
                if (!world.inBounds(v.row, v.col)) continue;
                
                if(i!=0 || j!=0){
                    if(colors[v] == GRAY){
                        colors[v] = YELLOW;
                        distancecost[v]= distancecost[curr]+costFn(curr, v, world) ;
                        parents[v] = curr;
                        pq.enqueue(v, distancecost[v]+ heuristic(v, end,world)+costFn(curr, v, world));
                        colorCell(world, v, YELLOW);
                    }else if(colors[v]== YELLOW && distancecost[curr]+costFn(curr, v, world) < distancecost[v]){
                        distancecost[v] =distancecost[curr]+costFn(curr, v, world);
                        parents[v] = curr;
                        pq.decreaseKey(v, distancecost[v] + heuristic(v, end, world));
                    }
                }
            }
        }
        
    }
    
    Vector<Loc> path;
    for (Loc curr = end; curr != start; curr = parents[curr]){ // going back and constucting the path
            path.insert(0, curr);
        }
        path.insert(0, start);
    
//	error("shortestPath is not implemented yet.");
    return path;
}

Set<Edge> createMaze(int numRows, int numCols){
    
    Map<Loc, Set<Loc> > clusters;
    TrailblazerPQueue<Edge> edgeQueue;
    Set<Edge> maze;
    int numClusters = numRows * numCols;
    
    for (int i = 0; i < numRows; ++i){ // creating cluster to Avoid loops in the tree
        for (int j = 0; j <numCols; ++j) {
            Loc loc = {i, j};
            Set<Loc> cls;
            cls.add(loc);
            clusters[loc]=cls;
        }
    }

    for(int i=0; i<numRows; i++){ // this loop connects cells toogether
        for(int j=0; j<numCols; j++){
            Loc* from = new Loc;
            from->row = i;
            from->col=j;
        

            if (j + 1 < numCols){ // until we reach bounds connectin below located dots
                Loc* to = new Loc;
                to->row = i;
                to->col=j+1;
                Edge* newEdge = new Edge; // greating edge connecting two locs
                newEdge->start = *from ;
                newEdge->end=*to;
                edgeQueue.enqueue(*newEdge, randomReal(0, 1));// giving edges random vals
            }
                        
            if (i + 1 < numRows){ // there we do same as previous but for x axis
                Loc* to = new Loc;
                to->row = i+1;
                to->col=j;
                Edge* newEdge = new Edge;
                newEdge->start= *from ;
                newEdge->end=*to;
                edgeQueue.enqueue(*newEdge, randomReal(0, 1));
            }
        }
    }
    
  
//
    while (numClusters>1){
            Edge edge= edgeQueue.dequeueMin();
            Loc a =edge.start;
            Loc b =edge.end;
            if (clusters[a]!=clusters[b]) {// If a and b are in different clusters, connect them
                Set<Loc> merged = clusters[a] +clusters[b];
               for (Loc loc :merged) {// margeing them in one set
                    clusters[loc] =merged;
                }

                maze.add(edge);
                numClusters--;
            }
        }
    
    
    
//	error("createMaze is not implemented yet.");
    return maze;
}
