#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <iomanip>

using namespace std;

// Custom Exception for Protected Reservoir Breach
class ReservoirBreachException : public runtime_error {
public:
    explicit ReservoirBreachException(const string& message)
        : runtime_error(message) {}
};

// ==========================================
// 1. Reservoir Class (Static Shared Resource)
// ==========================================
class Reservoir {
private:
    static double remainingWater;      // Shared resource across all plots
    static const double PROTECTED_MIN; // Fixed safety threshold

public:
    static void initialize(double initialWater) {
        if (initialWater < PROTECTED_MIN) {
            throw invalid_argument("Initial water cannot be below the protected minimum!");
        }
        remainingWater = initialWater;
    }

    static void allocateWater(double amount, const string& plotName) {
        if (remainingWater - amount < PROTECTED_MIN) {
            throw ReservoirBreachException(
                "DENIED [" + plotName + "]: Requesting " + to_string((int)amount) +
                "L would drop reservoir (" + to_string((int)remainingWater) +
                "L) below protected limit (" + to_string((int)PROTECTED_MIN) + "L)."
            );
        }
        remainingWater -= amount;
    }

    static void reportStatus(const string& context) {
        cout << "   [Reservoir Trace - " << context << "] "
             << "Remaining: " << fixed << setprecision(1) << remainingWater << " L "
             << "(Protected Reserve: " << PROTECTED_MIN << " L)" << endl;
    }

    static double getRemainingWater() {
        return remainingWater;
    }
};

double Reservoir::remainingWater = 0.0;
const double Reservoir::PROTECTED_MIN = 5000.0;

// ==========================================
// 2. Plot Class (Constant Members)
// ==========================================
class Plot {
private:
    const int plotID;
    const string cropName;
    const double dailyWaterReq;
    int priority;                     // 1 = Highest priority

public:
    Plot(int id, string crop, double req, int prio)
        : plotID(id), cropName(crop), dailyWaterReq(req), priority(prio) {}

    int getID() const { return plotID; }
    string getCropName() const { return cropName; }
    double getDailyReq() const { return dailyWaterReq; }
    int getPriority() const { return priority; }

    void displayInfo() const {
        cout << "Plot #" << plotID << " (" << setw(10) << left << cropName << ") | "
             << "Daily Req: " << setw(6) << right << dailyWaterReq << " L | "
             << "Priority: " << priority << endl;
    }
};

// ==========================================
// 3. IrrigationScheduler Class
// ==========================================
class IrrigationScheduler {
public:
    static void runSevenDaySchedule(vector<Plot*>& plots) {
        sort(plots.begin(), plots.end(), [](const Plot* a, const Plot* b) {
            return a->getPriority() < b->getPriority();
        });

        cout << "\n======================================================\n";
        cout << "       STARTING 7-DAY IRRIGATION SCHEDULE TRACE       \n";
        cout << "======================================================\n";

        for (int day = 1; day <= 7; ++day) {
            cout << "\n--- DAY " << day << " ---" << endl;

            for (const Plot* plot : plots) {
                string label = "Plot #" + to_string(plot->getID()) + " - " + plot->getCropName();
                try {
                    Reservoir::allocateWater(plot->getDailyReq(), label);
                    cout << " [APPROVED] " << label << " allocated "
                         << plot->getDailyReq() << " L (Priority " << plot->getPriority() << ")." << endl;
                    Reservoir::reportStatus("After " + label);
                }
                catch (const ReservoirBreachException& e) {
                    cout << " [EXCEPTION] " << e.what() << endl;
                    Reservoir::reportStatus("Unchanged");
                }
            }
        }

        cout << "\n======================================================\n";
        cout << "               7-DAY SCHEDULE COMPLETE                \n";
        cout << "======================================================\n";
    }
};

// ==========================================
// Main Console Application
// ==========================================
int main() {
    cout << "======================================================\n";
    cout << "         IRRIGATION WATER BUDGET CONTROLLER           \n";
    cout << "======================================================\n";

    double initialCapacity;
    cout << "Enter initial reservoir water volume in Liters (e.g., 35000): ";
    cin >> initialCapacity;

    try {
        Reservoir::initialize(initialCapacity);
    } catch (const exception& e) {
        cerr << "Initialization Error: " << e.what() << endl;
        return 1;
    }

    Plot p1(101, "Tomatoes", 1500.0, 2);
    Plot p2(102, "Wheat",    1200.0, 3);
    Plot p3(103, "Nursery",   800.0, 1);
    Plot p4(104, "Orchard",  2000.0, 4);
    Plot p5(105, "Pasture",  1000.0, 5);

    vector<Plot*> farmPlots = { &p1, &p2, &p3, &p4, &p5 };

    cout << "\n--- REGISTERED FARM PLOTS (FIXED CONSTRAINTS) ---\n";
    for (const Plot* p : farmPlots) {
        p->displayInfo();
    }

    Reservoir::reportStatus("Initial State");
    IrrigationScheduler::runSevenDaySchedule(farmPlots);

    return 0;
}