#include<stdio.h>
#include<vector>
#include<random>
#include<iomanip>

main()
{
//These are random values taken for the scope of experiment, they can be altered
const int K = 3;
const int N = 50;
const int T = 20;
const double alpha = 0.1;
int trials,t,i,k;
const int numTrials = 500;

std::vector<double> P = {0.2,0.3,0.5};
std::mt19937 rng(42);
/*This is basically a pseudorandom generator for stacking into probability distributions
from the library of C++ itself and whenever the experiment is repeated for a sample 
of data, it is seen that the new sample is collected from the same distribution(Like the 
Shrinking Bell Curve in case of Gaussian Variance) and that the experiment repeats 
from the fixed SEED number 42, thus generating a repeatitive pattern*/

std::vector<double> AvgMaxProb(T + 1, 0.0);

//Tracking the maximum average probability

for (trials = 1; trials <= numTrials; trials++)
{
   std::vector<double> P_1 = P;
   
   for(t = 1; t <= T; t++)
   {
   	std::discrete_distribution<int> dist(P_1.begin(), P_1.end());
   	std::vector<int> counts (K,0);
   	
   	
   	//This one helps us tally how many times each category gets picked and in a set of N given samples
   	for( i = 1; i <= N; i++)
   	{
   	   counts[dist(rng)]++;	
	}
	
	//Calculating the max average Probability
	double maxP = 0.0;
	for( k = 0; k < K; k++)
	{
		double empProb = static_cast<double>(counts[k])/N;
		P_1[k] = (1 - alpha)* empProb + alpha*P[k];
		
		/* Alpha is basically a blending weight between 0<1; which helps us to keep a 
		positive pull even when rare frequencies start disappearing. If we calculate the
		sum of the about formula we will see that alpha cancels out on both the sides 
		abd we recieve sum = alpha - alpha + 1 which is equal to 1. Thus our probability 
		does not change on calculating it with a blending factor but also helps real 
		life models in AI to maintain their frequency even when it stoops low.*/
		
		
		if (P_1[k] > maxP)
		{
			maxP = P_1[k];
		}
		
	}
	
	AvgMaxProb[t] += maxP;
    if (maxP > AvgMaxProb[t]) 
	{
       AvgMaxProb[t] = maxP;
    } 
        
        
   	printf("%5s%15s" , "Gen", "Avg Max Prob");
	for (t = 1; t <=T; t++)
	{
	   printf ("%5d%15.4lf"  , t, AvgMaxProb[t]/numTrials);
	}
   } 	
}
}
