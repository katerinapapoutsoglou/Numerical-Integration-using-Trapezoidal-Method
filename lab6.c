#include <stdio.h>
#include<math.h>

/* Function to integrate. */
double eval(double x);


/*first function,calculate the area of the trapezoid*/
double function_area(double basis_one,double basis_two, double height)
	{
		double area;
		area=((basis_two+basis_one)*height)/2.0;

		return(area);
	}

/*second function,calculate the sum of intervals*/
double function_sum(double edge_one, double edge_two, int number_interval)
	{  
        int i;
        double sum_of_intervals=0, internal, height;

     
    height=(edge_two-edge_one)/(double)number_interval;

    
     for(i=0; i<number_interval; i++)
        {
            internal=function_area(eval(edge_one),eval(edge_one+height),height);
            sum_of_intervals+=internal;
            edge_one=edge_one+height;
        }
        return(sum_of_intervals);
    }

/*third function, calculate the number of intervals that were used*/
int function_number_slices(double edge_one , double edge_two, 
                              int max_slices, double min_diff_internal)
    {
        int j;
        double current_internal, previous_internal=0, difference=0;
        for(j=1; j<=max_slices && difference>=min_diff_internal; j++)
        {
            current_internal=function_sum(edge_one,edge_two,j);
            previous_internal=function_sum(edge_one,edge_two,j-1);
            difference=fabs(current_internal-previous_internal);
           
            printf("%2d: %6.2lf %6.2lf",  j, current_internal, difference);
            
        }
        return(j-1);
    }



/*forth function, calculate the percentage of slices*/
void function_percentage(int number_interval,int max_slices)
    { double percent;

     percent=(((double)number_interval/(double)max_slices)*100.0);
    
     printf("Percent: %.2lf%%\n", percent);


        if(percent<25.0)
            {
                printf("<25%%\n");
            }
        else if(percent>=25.0 && percent<=75.0)
            {
                 printf("25-75%%\n");
            }
        else if(percent>75.0)
            {
                 printf(">75%%\n");
            }

       
        return;


    }

int main (int argc, char *argv[]) 
{ 
    int max_slices, number_loop;
    double edge_one, edge_two, min_diff_internal=0.01 ;


	printf("Intervals:\n");
	scanf("%lf-%lf", &edge_one, &edge_two);

	printf("Max slices:\n");
	scanf("%d", &max_slices);

    number_loop=function_number_slices(edge_one, edge_two, max_slices, min_diff_internal);
    
    printf("Slices: %d\n",number_loop );

    function_percentage(number_loop, max_slices);
    
    
         

    return 0;
}
		
