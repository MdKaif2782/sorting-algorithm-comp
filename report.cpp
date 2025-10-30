#include<iostream>
#include<vector>
#include<ctime>
#include<cstdlib>
#include<chrono>
#include<algorithm>
#include<fstream>
#include<map>
#include<numeric>
using namespace std;
using namespace std::chrono;

// Random number generator
vector<int> generateRandomNum(int N, int start, int end) {
    vector<int> v;
    static bool seeded = false;
    if (!seeded) {
        srand(358);
        seeded = true;
    }
    for(int i = 0; i < N; i++) {
        int val = start + rand() % (end - start + 1);
        v.push_back(val);
    }
    return v;
}

// Sorting Algorithms
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        swap(arr[i], arr[min_idx]);
    }
}

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void stlSort(vector<int>& arr) {
    sort(arr.begin(), arr.end());
}

// Function to calculate frequency distribution
map<int, int> calculateFrequency(const vector<int>& arr) {
    map<int, int> freq;
    for (int num : arr) {
        freq[num]++;
    }
    return freq;
}

// Function to write frequency data to CSV for visualization
void writeFrequencyToCSV(const map<int, int>& freq, const string& filename) {
    ofstream file(filename);
    file << "Number,Frequency\n";
    for (const auto& pair : freq) {
        file << pair.first << "," << pair.second << "\n";
    }
    file.close();
}

// Function to write timing data to CSV
void writeTimingToCSV(const vector<vector<long long>>& timingData, const vector<int>& sizes) {
    ofstream file("sorting_timing.csv");
    file << "Array Size,Insertion Sort,Selection Sort,Bubble Sort,STL Sort\n";
    for (size_t i = 0; i < sizes.size(); i++) {
        file << sizes[i];
        for (size_t j = 0; j < timingData[i].size(); j++) {
            file << "," << timingData[i][j];
        }
        file << "\n";
    }
    file.close();
}

// Function to verify if array is sorted
bool isSorted(const vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

int main() {
    vector<int> sizes = {50, 100, 500, 1000, 5000, 10000, 20000, 50000, 100000, 500000, 800000, 1000000};
    
    // Store timing results: [size_index][algorithm_index]
    vector<vector<long long>> timingData(sizes.size(), vector<long long>(4, 0));
    
    cout << "Sorting Algorithm Performance Comparison\n";
    cout << "========================================\n";
    cout << "Testing ALL algorithms for ALL sizes (this may take a while)...\n";
    
    for (size_t i = 0; i < sizes.size(); i++) {
        int N = sizes[i];
        cout << "\nTesting with array size: " << N << endl;
        
        // Generate random dataset
        vector<int> original = generateRandomNum(N, 1, 100);
        
        // Test each sorting algorithm
        vector<int> temp;
        
        // Insertion Sort
        temp = original;
        auto start1 = high_resolution_clock::now();
        insertionSort(temp);
        auto end1 = high_resolution_clock::now();
        auto duration1 = duration_cast<milliseconds>(end1 - start1);
        timingData[i][0] = duration1.count();
        cout << "Insertion Sort: " << duration1.count() << " ms" 
             << " (" << (isSorted(temp) ? "Sorted" : "NOT Sorted") << ")" << endl;
        
        // Selection Sort
        temp = original;
        auto start2 = high_resolution_clock::now();
        selectionSort(temp);
        auto end2 = high_resolution_clock::now();
        auto duration2 = duration_cast<milliseconds>(end2 - start2);
        timingData[i][1] = duration2.count();
        cout << "Selection Sort: " << duration2.count() << " ms"
             << " (" << (isSorted(temp) ? "Sorted" : "NOT Sorted") << ")" << endl;
        
        // Bubble Sort
        temp = original;
        auto start3 = high_resolution_clock::now();
        bubbleSort(temp);
        auto end3 = high_resolution_clock::now();
        auto duration3 = duration_cast<milliseconds>(end3 - start3);
        timingData[i][2] = duration3.count();
        cout << "Bubble Sort: " << duration3.count() << " ms"
             << " (" << (isSorted(temp) ? "Sorted" : "NOT Sorted") << ")" << endl;
        
        // STL Sort
        temp = original;
        auto start4 = high_resolution_clock::now();
        stlSort(temp);
        auto end4 = high_resolution_clock::now();
        auto duration4 = duration_cast<milliseconds>(end4 - start4);
        timingData[i][3] = duration4.count();
        cout << "STL Sort: " << duration4.count() << " ms"
             << " (" << (isSorted(temp) ? "Sorted" : "NOT Sorted") << ")" << endl;
        
        // Generate frequency data for the first few sizes and the largest size
        if (N == 50 || N == 1000 || N == 1000000) {
            map<int, int> freq = calculateFrequency(original);
            string filename = "frequency_" + to_string(N) + ".csv";
            writeFrequencyToCSV(freq, filename);
            cout << "Frequency data saved to: " << filename << endl;
        }
    }
    
    // Write timing data to CSV
    writeTimingToCSV(timingData, sizes);
    cout << "\nTiming data saved to: sorting_timing.csv" << endl;
    
    // Generate Python script for visualization
    ofstream pyScript("create_charts.py");
    pyScript << R"(
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import os

# Set style for better plots
plt.style.use('seaborn-v0_8')
sns.set_palette("husl")

# Read timing data
try:
    timing_df = pd.read_csv('sorting_timing.csv')
    
    # Create line chart for time complexity comparison
    plt.figure(figsize=(12, 8))
    
    algorithms = ['Insertion Sort', 'Selection Sort', 'Bubble Sort', 'STL Sort']
    markers = ['o', 's', '^', 'D']
    
    for algo, marker in zip(algorithms, markers):
        if algo in timing_df.columns:
            plt.plot(timing_df['Array Size'], timing_df[algo], 
                    label=algo, marker=marker, linewidth=2, markersize=6)
    
    plt.xscale('log')
    plt.yscale('log')
    plt.xlabel('Input Size (log scale)')
    plt.ylabel('Execution Time (ms, log scale)')
    plt.title('Sorting Algorithm Time Complexity Comparison\n(All Algorithms Tested for All Sizes)')
    plt.legend()
    plt.grid(True, which="both", ls="-", alpha=0.2)
    plt.tight_layout()
    plt.savefig('sorting_performance.png', dpi=300, bbox_inches='tight')
    plt.show()
    
    # Create regular scale plot for better visibility of smaller values
    plt.figure(figsize=(12, 8))
    
    for algo, marker in zip(algorithms, markers):
        if algo in timing_df.columns:
            plt.plot(timing_df['Array Size'], timing_df[algo], 
                    label=algo, marker=marker, linewidth=2, markersize=6)
    
    plt.xscale('log')
    plt.xlabel('Input Size (log scale)')
    plt.ylabel('Execution Time (ms)')
    plt.title('Sorting Algorithm Time Complexity Comparison\n(Linear Time Scale)')
    plt.legend()
    plt.grid(True, which="both", ls="-", alpha=0.2)
    plt.tight_layout()
    plt.savefig('sorting_performance_linear.png', dpi=300, bbox_inches='tight')
    plt.show()
    
    # Create bar charts for frequency distribution
    frequency_files = [f for f in os.listdir('.') if f.startswith('frequency_') and f.endswith('.csv')]
    
    for freq_file in frequency_files:
        try:
            freq_df = pd.read_csv(freq_file)
            size = freq_file.replace('frequency_', '').replace('.csv', '')
            
            plt.figure(figsize=(15, 6))
            plt.bar(freq_df['Number'], freq_df['Frequency'], 
                   color='skyblue', edgecolor='black', alpha=0.7)
            plt.xlabel('Number')
            plt.ylabel('Frequency')
            plt.title(f'Frequency Distribution of Random Numbers (N={size})')
            plt.xticks(range(1, 101, 5))
            plt.grid(True, alpha=0.3)
            plt.tight_layout()
            plt.savefig(f'frequency_distribution_{size}.png', dpi=300, bbox_inches='tight')
            plt.show()
            
        except Exception as e:
            print(f"Error processing {freq_file}: {e}")
    
    print("Charts generated successfully!")
    print("Files created:")
    print("- sorting_performance.png: Line chart with log scale")
    print("- sorting_performance_linear.png: Line chart with linear time scale")
    print("- frequency_distribution_*.png: Bar charts for frequency distribution")
    print("- sorting_timing.csv: Raw timing data")
    print("- frequency_*.csv: Raw frequency data")

except Exception as e:
    print(f"Error: {e}")
    print("Make sure the CSV files are generated by the C++ program first.")

print("\nTo create charts manually:")
print("1. Install Python packages: pandas, matplotlib, seaborn")
print("2. Run: python create_charts.py")
)";
    pyScript.close();
    
    cout << "\nPython visualization script created: create_charts.py" << endl;
    cout << "\nTo generate charts:" << endl;
    cout << "1. Install Python: https://www.python.org/downloads/" << endl;
    cout << "2. Install required packages: pip install pandas matplotlib seaborn" << endl;
    cout << "3. Run: python create_charts.py" << endl;
    cout << "\nNote: Testing all algorithms for large sizes may take significant time," << endl;
    cout << "especially for Insertion, Selection, and Bubble sorts with 1,000,000 elements." << endl;
    
    return 0;
}