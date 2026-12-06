# 🌱 Irrigation Water Budget Controller (C++)

## 📌 Project Overview

The **Irrigation Water Budget Controller** is a C++ console-based application designed to manage and monitor water allocation across multiple agricultural plots over a 7-day irrigation schedule.

The system uses a shared reservoir to distribute water among different farm plots while maintaining a protected minimum water reserve of **5,000 liters**.

It ensures that water is allocated according to plot priorities and prevents the reservoir from going below its safety threshold using a custom exception-handling mechanism.

## 🎯 Project Objectives

- Manage a shared water reservoir for multiple agricultural plots.
- Allocate water based on crop-specific daily requirements.
- Prioritize irrigation according to plot priority.
- Maintain a minimum protected water reserve of 5,000 liters.
- Prevent unauthorized water allocation.
- Demonstrate Object-Oriented Programming (OOP) concepts in C++.
- Generate a detailed 7-day irrigation schedule and reservoir status report.

## ✨ Key Features

1. **Static Shared Reservoir:** A single reservoir resource is shared among all agricultural plots.

2. **Protected Water Reserve:** The system maintains a minimum reserve of 5,000 liters.

3. **Priority-Based Allocation:** Water is distributed according to plot priority, where priority 1 represents the highest priority.

4. **Custom Exception Handling:** A custom `ReservoirBreachException` prevents water allocation if it would violate the protected reserve.

5. **Seven-Day Scheduling:** The system simulates water distribution for seven consecutive days.

6. **Constant Plot Information:** Plot ID, crop name, and daily water requirements are declared as constant members.

7. **Reservoir Monitoring:** The remaining water level is displayed after every successful allocation.

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Standard:** C++11 or later
- **Concepts:** Object-Oriented Programming (OOP)
- **Libraries:**
  - `iostream`
  - `vector`
  - `string`
  - `algorithm`
  - `stdexcept`
  - `iomanip`

## 🧠 OOP Concepts Implemented

| Concept | Implementation |
|---|---|
| Classes and Objects | Reservoir, Plot, IrrigationScheduler |
| Encapsulation | Private data members |
| Static Members | Shared reservoir water |
| Constant Members | Fixed plot information |
| Inheritance | Custom exception inherits from `runtime_error` |
| Exception Handling | try-catch mechanism |
| STL | Vector and sorting algorithm |
| Lambda Function | Priority-based plot sorting |

## 🌾 Registered Farm Plots

The application manages the following five agricultural plots:

| Plot ID | Crop Name | Daily Water Requirement | Priority |
|---|---|---:|---:|
| 101 | Tomatoes | 1,500 L | 2 |
| 102 | Wheat | 1,200 L | 3 |
| 103 | Nursery | 800 L | 1 |
| 104 | Orchard | 2,000 L | 4 |
| 105 | Pasture | 1,000 L | 5 |

**Note:** Priority 1 has the highest irrigation priority.

## ⚙️ How the System Works

1. The user enters the initial reservoir water capacity.
2. The system validates the initial water volume against the protected minimum.
3. Five agricultural plots are registered with their respective water requirements and priorities.
4. The plots are sorted according to priority.
5. The irrigation scheduler starts a 7-day simulation.
6. Each plot requests its daily water allocation.
7. The reservoir checks whether the allocation would reduce water below 5,000 liters.
8. If sufficient water is available, the allocation is approved.
9. If the allocation violates the protected limit, a custom exception is thrown and the allocation is denied.
10. The reservoir status is displayed after each allocation attempt.

##