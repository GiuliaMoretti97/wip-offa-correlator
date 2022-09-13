//prviamo a leggere i file delle stazioni
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector> 
using namespace std;

 int main()
{
//oper files for write and read 
std::fstream stz1 ("station1.txt");
std::fstream stz2 ("station2.txt");

//se file è aperto...
if (stz1.is_open())
{
   std::cout << "file 1 aperto! \n ";
   string line,element;
   double t;
   vector<double> i;
   vector<double> q;
   stringstream ss;
   while (std::getline(stz1,line))
   {
      ss << line;
      int count=0;
      while (ss >> t)
      {
         if (count % 2 == 0)
            { i.push_back(t);}
         else 
            { q.push_back(t);}              
         count++;
      }
     ss.clear();
    }
    int ind;
   std::cout <<"Vettore I \n";
   for (ind=0; ind<10; ind++)
       { std:: cout<< i[ind] <<" "; }
       std::cout <<" \n Vettore Q \n";
   for (ind=0; ind<10; ind++)
       { std::cout << q[ind] <<" "; }
       std::cout <<"\n";  
}
return 0;
}

