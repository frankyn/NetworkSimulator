#include <iostream>
#include "Graph.h"
#include "GraphIO.h"
#include "GraphRouter.h"
#include "Poisson.h"

using namespace std;

/*
     Number of packets a flow sends in one tick, drawn from the Poisson
     distribution in Poisson.h (lambda = 0.5) by walking its CDF.
*/
int poissonArrivals ( ) {
     double u = rand ( ) / ( RAND_MAX + 1.0 );
     int k = 0;
     double cdf = poissonFormula ( 0 );
     while ( u >= cdf && k < 20 ) {
          k++;
          cdf += poissonFormula ( k );
     }
     return k;
}

int main ( int argc, char ** argv ) {
     if ( argc != 3 ) {
          cout << "To run this you need arguments: <seed> <graph_filename>" << endl;
          exit ( 0 );
     } 
     string seedNumber = argv[1];
     string fileName = argv[2];

     srand ( atoi( seedNumber.c_str() ) );

     //GraphRouter ( maxQueueSize for routers , )
     GraphRouter graphRouter ( 30 ); //We just want to reuse the graph so we will create a router based off its information once it's loaded in.
     GraphIO * graphIO = (GraphIO*)&graphRouter; //Use graphRouter Graph by typecasting it into GraphIO so we can use it to load in the file.
     
     
     /*
     if ( !graphRouter.create ( 150 ) ) {
          cout << "Unable to create graph" << endl;
     }
     
     cout << "Created graph" << endl;
     
     if ( !graphRouter.generateEdges ( ) ) {
          cout << "Unable to generate edges" << endl;          
     }     
     
     cout << "Generated graph" << endl;
     if ( !graphIO->write ( fileName ) ) {
          cout << "Unable to save graph to " << fileName <<endl;
     }
     
     cout << "Graph was saved to " << fileName << endl;

     */

     if ( !graphIO->read ( fileName ) ) {
          cout << "Unable to read graph from " << fileName << endl;
          exit ( 0 );
     }
     
     cout << "Graph was read from " << fileName <<endl;
    

     if ( !graphIO->checkConnectivity ( ) ) {
          cout << "Graph wasn't completely connected " << fileName << "." <<endl;
          exit ( 0 );
     }
     
     cout << "Graph is completely connected " << fileName << "." <<endl;



     if ( !graphIO->findShortestPaths ( ) ) {
          cout << "Unable to find shortest paths" << endl;
          exit ( 0 );
     }

     cout << "Shortest Paths found." << endl;

     /*
          Randomly Select 20 source / destination pairs in the network and transmit create packets to transmit.
          Packets per flow per tick follow a Poisson distribution (lambda = 0.5).
          Run for : 1000 seconds // 0 -> 1000 while i = 0 and i < 1000
          Total number of packets generated // need a counter for this.
          Total number of packets that reached destination
          Average packet transmission time for each transmission
          Max, min, and avg time for completion for the transmissions
          Max, min, and avg number of packets dropped at a router.
     */

     int flows[20][2] = { { 20 , 15 }, { 1 , 149 }, { 24 , 32 }, { 35 , 89 }, { 9 , 15 }, { 15 , 7 }, { 11 , 25 }, { 17 , 52 }, { 97 , 12 }, { 105 , 50 },
                          { 7 , 2 }, { 33 , 82 }, { 5 , 76 }, { 3 , 18 }, { 50 , 56 }, { 20 , 29 }, { 90 , 15 }, { 19 , 74 }, { 23 , 120 }, { 115 , 145 } };
     for ( int i = 0 ; i < 1000 ; i++ ) {
          //Each flow sends a Poisson-distributed number of packets this tick.
          for ( int f = 0 ; f < 20 ; f++ ) {
               int packets = poissonArrivals ( );
               for ( int p = 0 ; p < packets ; p++ ) {
                    graphRouter.send ( flows[f][0] , flows[f][1] );
               }
          }
          graphRouter.run ( );
     }

     //Print out all gathered statistics
     cout << "Routing Statistics: " << endl;
     cout << "Total number of packets generated: " << graphRouter.getTotalGeneratedPackets ( ) << endl;
     cout << "Total number of packets that reached destination: " << graphRouter.getTotalSuccessfulPackets ( ) << endl;
     
     /*
          We need to add in packet transmission time for each transmission but does that mean per packet?
          I'm just going to print out average packet transmission time for all packets.
     */
     //cout << "Average packet transmission time for each transmission: " << graphRouter.getAveragePacketTransmission ( ) << endl;
      
     //Print out completion time and dropped packet statistics.
     cout << "Time for completion for the transmissions: " << endl
          << "Max: " << graphRouter.getMaxTransmissionTime ( ) << " seconds" << endl
          << "Min: " << graphRouter.getMinTransmissionTime ( ) << " seconds" << endl
          << "Avg: " << graphRouter.getAvgTransmissionTime ( ) << " seconds" << endl;

     cout << "Number for packets dropped at a router: " << endl
          << "Max: " << graphRouter.getMaxLostPackets ( ) << endl
          << "Min: " << graphRouter.getMinLostPackets ( ) << endl
          << "Avg: " << graphRouter.getAvgLostPackets ( ) << endl;
     

     graphIO = NULL;

     exit ( 0 );
     return 0;
}
