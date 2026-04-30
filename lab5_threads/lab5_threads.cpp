#include <iostream>
#include <chrono>
#include <climits>
#include <utility>

#if defined(_OPENMP)
#include <omp.h>
#else
inline double omp_get_wtime() {
    typedef std::chrono::steady_clock steady_clock_t;
    static const steady_clock_t::time_point start = steady_clock_t::now();
    return std::chrono::duration<double>(steady_clock_t::now() - start).count();
}

inline void omp_set_nested(int) {}
inline void omp_set_max_active_levels(int) {}
#endif

using namespace std;

const int rows = 10000;
const int cols = 10000;
int arr[rows][cols];

void init_arr();
long long sumOfElements(int);
pair<int, int> getMinSum(int);

int main(){
    init_arr();

    omp_set_max_active_levels(2);
    double t1 = omp_get_wtime();
#pragma omp parallel sections
    {
#pragma omp section
        {
            cout << "total sum 1 = " << sumOfElements(1) << endl;
            cout << "total sum 2 = " << sumOfElements(2) << endl;
            cout << "total sum 4 = " << sumOfElements(4) << endl;
            cout << "total sum 8 = " << sumOfElements(8) << endl;
            cout << "total sum 16 = " << sumOfElements(16) << endl;
            cout << "total sum 32 = " << sumOfElements(32) << endl;
        }
#pragma omp section
        {
            pair<int, int> result = getMinSum(1);
            cout << "min sum = " << result.first << "in row = " << result.second << endl;

            result = getMinSum(2);
            cout << "min sum = " << result.first << "in row = " << result.second << endl;

            result = getMinSum(4);
            cout << "min sum = " << result.first << "in row = " << result.second << endl;

            result = getMinSum(8);
            cout << "min sum = " << result.first << "in row = " << result.second << endl; 
            
            result = getMinSum(16);
            cout << "min sum = " << result.first << "in row = " << result.second << endl;
            
            result = getMinSum(32);
            cout << "min sum = " << result.first << "in row = " << result.second << endl;


        }
    }
    double t2 = omp_get_wtime();

    cout << "Total time - " << t2 - t1 << " seconds" << endl;
    return 0;
}

void init_arr() {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            arr[i][j] = 1;
        }     
    }

	arr[2][2] = -100;
}



long long sumOfElements(int numOfThreads) {
    long long sum = 0;
    double t1 = omp_get_wtime();
#pragma omp parallel for reduction(+:sum) num_threads(numOfThreads)
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++) {
            sum += arr[i][j];
        }
    }

    double t2 = omp_get_wtime();
    cout << "total sum " << numOfThreads << " threads worked - " << t2 - t1 << " seconds" << endl;
    return sum;    
}



pair<int, int> getMinSum(int numOfThreads) {
    pair<int, int> result = make_pair(INT_MAX, -1);
    double t1 = omp_get_wtime();

#pragma omp parallel num_threads(numOfThreads)
    {
        pair<int, int> localresult = make_pair(INT_MAX, -1);
#pragma omp for
        for (int i = 0; i < rows; i++)
        {
            int sumOfRow = 0;
            for (int j = 0; j < cols; j++) {
                sumOfRow += arr[i][j];
            }

            if (sumOfRow < localresult.first)
            {
                localresult.first = sumOfRow;
                localresult.second = i;
            }
        }
#pragma omp critical
        {
            if (localresult.first < result.first) {
                result.first = localresult.first;
                result.second = localresult.second;
            }
        }
    }
    double t2 = omp_get_wtime();
    cout << "min sum " << numOfThreads << " threads worked - " << t2 - t1 << " seconds" << endl;
    return result;
}