#include<stdio.h>
#include<vector>
#include<cmath>
#include<random>
#include<iostream>

double Mean(double samples[], int n) //Calculating Mean
{
    double sum = 0.0, curr_Mean;
	int i;
	
	if (n > 0)
	{
	for (i = 0; i < n; i++)
	{
	   sum += samples[i];	
	} 
	
	curr_Mean = (sum / n);
    }
	else if (n <= 0)
	{
		return 0.0;
	}
	return curr_Mean;	
}

double MLEVariance (double samples[] , int n) //Calculate Variance
{
	double sum = 0.0, mean2, curr_Varnc;
	int i;
	mean2 = Mean( samples , n);
	
	if (n <= 0)
	{
		return 0.0;
	}
	
	else if (n > 0)
	{
		for (i = 0; i < n; i++)
		{
			sum += samples[i] * samples[i];
		}
	  curr_Varnc = (sum/n) - (mean2 * mean2);
	}
	
	return curr_Varnc;
}
main()
{
int MAX_N = 1000; 
int N = 100; //No.of samples per generation
int T = 20; //No.of generations
int num_trials = 40; // independent trials to average over
double samples[MAX_N]; 
const int MAX_T = 30;
double avgVar[MAX_T + 1] = {0.0};
int i;

double curr_Mean = 0.0;
double curr_Var = 1.0;

std::mt19937 gen(42);

printf("Gen |     Mean     |   MLE Var    | Theoretical Var\n");
printf("----+--------------+--------------+----------------\n");

int trials;
for (trials = 0; trials < num_trials; trials++)
{
for (i = 1; i <= T; i++)
{
	//Converting Variance to Standard Deviation
	double curr_Std = 0.0;
	if (curr_Var > 0.0 )
	{
		curr_Std = std::sqrt(curr_Var);
	}
	
	//Creating a normal distribution chart
	std::normal_distribution<double> dist(curr_Mean, curr_Std);
	for (i = 0; i < N; i++)
	{
		samples[i] = dist(gen);
	}
	
	//Estimating the mean and variance from a new Synthetic Batch
	double nextMean = Mean(samples, N);
    double nextVar = MLEVariance(samples, N);
    
    //updating the new mean and variance
    curr_Mean = nextMean;
    curr_Var = nextVar;
   
    
    avgVar[i] += curr_Var;
}

printf("Trials: %d | Samples per gen (N): %d\n", num_trials, N);
    printf("Gen | Avg Sim Var  | Theoretical Var | Abs Error\n");
    printf("----+--------------+-----------------+----------\n");
    
    double meanSumVar = avgVar[i]/ N;
    double shrinkFactor = (double)(N-1)/(double)(N);
    double t_shrinkFactor = std::pow(shrinkFactor, i) * 1.0;
    double abs_error = meanSimVar - t_shrinkFactor;
    
    printf("%d  |      %lf     |       %lf        |    %lf \n" , i, meanSumVar, t_shrinkFactor, abs_error);
    
    
}
	
}
