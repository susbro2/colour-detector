#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>
#include <thread>
#include <chrono>
#include <vector>
#include <numeric>
#include <sstream>
#include <cstdlib>  // For rand(), srand()
#include <ctime>    // For time()

// --- Configuration ---
const int MAX_SENSOR_VALUE = 65535; 
const size_t FILTER_WINDOW_SIZE = 10; // Number of readings to average for smoothing

// --- Data Structures ---
struct SensorReading {
    int rawR, rawG, rawB, rawC;
};

struct ColorHSV {
    double h; // Hue: 0.0 - 360.0
    double s; // Saturation: 0.0 - 1.0
    double v; // Value/Brightness: 0.0 - 1.0
};

// --- 1. Mock Hardware Communication (Unchanged) ---
SensorReading readSensorData() {
    // --- REAL WORLD: Replace this block with actual hardware I/O code ---
    
    static int simulation_step = 0;
    simulation_step++;

    SensorReading reading;

    // Simulate a wider range of colors over time (Red, Orange, Yellow, Green, Cyan, Blue, Magenta)
    if (simulation_step % 70 < 10) { // Red
        reading = {50000, 15000, 10000, 60000};
    } else if (simulation_step % 70 < 20) { // Orange (R high, G medium, B low)
        reading = {45000, 30000, 10000, 70000}; 
    } else if (simulation_step % 70 < 30) { // Yellow
        reading = {45000, 45000, 15000, 70000};
    } else if (simulation_step % 70 < 40) { // Green
        reading = {12000, 48000, 11000, 60000};
    } else if (simulation_step % 70 < 50) { // Cyan (G high, B high, R low)
        reading = {10000, 40000, 45000, 75000};
    } else if (simulation_step % 70 < 60) { // Blue
        reading = {10000, 12000, 52000, 60000};
    } else { // Purple/Magenta (R high, B high, G low)
        reading = {40000, 10000, 45000, 70000};
    }

    // Add significant random noise (Smoothing helps with this)
    reading.rawR += (rand() % 4000) - 2000;
    reading.rawG += (rand() % 4000) - 2000;
    reading.rawB += (rand() % 4000) - 2000;
    reading.rawC += (rand() % 4000) - 2000;

    // Ensure values remain positive
    reading.rawR = std::max(0, reading.rawR);
    reading.rawG = std::max(0, reading.rawG);
    reading.rawB = std::max(0, reading.rawB);
    reading.rawC = std::max(0, reading.rawC);

    return reading;
}

// --- Data Smoothing Class: Moving Average Filter (Unchanged) ---
struct DataSmoother {
    std::vector<int> historyR, historyG, historyB, historyC;
    const size_t windowSize = FILTER_WINDOW_SIZE;

    void addReading(const SensorReading& reading) {
        historyR.push_back(reading.rawR);
        historyG.push_back(reading.rawG);
        historyB.push_back(reading.rawB);
        historyC.push_back(reading.rawC);

        if (historyR.size() > windowSize) {
            historyR.erase(historyR.begin());
            historyG.erase(historyG.begin());
            historyB.erase(historyB.begin());
            historyC.erase(historyC.begin());
        }
    }

    SensorReading getAveragedReading() const {
        if (historyR.empty()) {
            return {0, 0, 0, 0};
        }

        long long sumR = std::accumulate(historyR.begin(), historyR.end(), 0LL);
        long long sumG = std::accumulate(historyG.begin(), historyG.end(), 0LL);
        long long sumB = std::accumulate(historyB.begin(), historyB.end(), 0LL);
        long long sumC = std::accumulate(historyC.begin(), historyC.end(), 0LL);

        int count = historyR.size();
        
        return {
            static_cast<int>(sumR / count),
            static_cast<int>(sumG / count),
            static_cast<int>(sumB / count),
            static_cast<int>(sumC / count)
        };
    }
};

// --- 2. RGB to HSV Conversion ---

/**
 * @brief Converts normalized RGB (0.0-1.0) to HSV (H: 0-360, S: 0-1, V: 0-1).
 * * @param r_norm Normalized Red component.
 * @param g_norm Normalized Green component.
 * @param b_norm Normalized Blue component.
 * @return ColorHSV Struct containing the converted H, S, and V values.
 */
ColorHSV rgb_to_hsv(double r_norm, double g_norm, double b_norm) {
    ColorHSV hsv = {0.0, 0.0, 0.0};
    
    double max_val = std::max({r_norm, g_norm, b_norm});
    double min_val = std::min({r_norm, g_norm, b_norm});
    double delta = max_val - min_val;

    hsv.v = max_val; // Value (Brightness)

    // Calculate Saturation
    if (max_val == 0.0) {
        hsv.s = 0.0;
        hsv.h = 0.0; // Achromatic (Gray, Black, White)
        return hsv;
    }

    hsv.s = delta / max_val;

    // Calculate Hue
    if (delta == 0.0) {
        hsv.h = 0.0; // Achromatic
    } else if (max_val == r_norm) {
        hsv.h = 60.0 * fmod((g_norm - b_norm) / delta, 6.0);
    } else if (max_val == g_norm) {
        hsv.h = 60.0 * ((b_norm - r_norm) / delta + 2.0);
    } else { // max_val == b_norm
        hsv.h = 60.0 * ((r_norm - g_norm) / delta + 4.0);
    }

    // Ensure Hue is positive (0 to 360)
    if (hsv.h < 0.0) {
        hsv.h += 360.0;
    }
    
    return hsv;
}

// --- 3. Enhanced Color Mapping Logic using HSV ---

std::string mapHSVToColor(const ColorHSV& hsv) {
    // V is Value (Brightness), S is Saturation (Colorfulness)
    const double H = hsv.h;
    const double S = hsv.s;
    const double V = hsv.v;
    
    // 3.1 Handle Achromatic Colors (Black, White, Gray)
    // Low Value = Black/Dark
    if (V < 0.15) { 
        return "BLACK/Very Dark";
    }
    
    // Low Saturation = White/Gray/Light
    if (S < 0.25) { 
        if (V > 0.85) {
            return "WHITE/Very Light Gray";
        }
        if (V > 0.45) {
            return "GRAY/Neutral";
        }
        return "DARK GRAY";
    }

    // 3.2 Handle Chromatic Colors (based on Hue)
    
    // Check for BROWN (Low Saturation, Medium-Low Value, Orange/Red Hue)
    if (S > 0.4 && V < 0.5 && (H < 35.0 || H > 330.0)) { 
         return "BROWN";
    }

    // Check for PINK/PASTEL (High Value, Medium Saturation)
    if (V > 0.7 && S > 0.25 && H > 280.0 && H < 340.0) {
        return "PINK/Rose";
    }
    
    // Define the primary and secondary hue ranges (in degrees)
    if (H >= 0.0 && H < 35.0) { 
        return "RED";
    } else if (H >= 35.0 && H < 65.0) { 
        return "ORANGE"; // Includes R->Y shift
    } else if (H >= 65.0 && H < 95.0) { 
        return "YELLOW";
    } else if (H >= 95.0 && H < 155.0) {
        return "LIME GREEN/Chartreuse"; // Includes Y->G shift
    } else if (H >= 155.0 && H < 200.0) {
        return "GREEN";
    } else if (H >= 200.0 && H < 235.0) {
        return "CYAN/TEAL"; // Includes G->B shift
    } else if (H >= 235.0 && H < 280.0) {
        return "BLUE";
    } else if (H >= 280.0 && H < 330.0) {
        return "PURPLE/MAGENTA"; // Includes B->R shift
    } else { // 330.0 to 360.0
        return "RED"; // Red wraps around the 360-degree mark
    }
}


void runDetectionLoop() {
    std::cout << "--- C++ Advanced Color Detector Running ---" << std::endl;
    std::cout << "Method: RGB -> HSV Conversion + Moving Average Filter (Window Size: " << FILTER_WINDOW_SIZE << ")" << std::endl;
    std::cout << "Reading sensor every 50ms (20 times per second). (Ctrl+C to stop)..." << std::endl;

    DataSmoother smoother;

    while (true) {
        // Step 1: Read the latest raw data
        SensorReading raw = readSensorData();
        
        // Step 2: Add raw data to the smoothing buffer
        smoother.addReading(raw);

        // Step 3: Get the averaged, smoothed reading for calculation
        SensorReading smoothed = smoother.getAveragedReading();
        
        if (smoothed.rawC <= 0) {
            std::cerr << "Error: Invalid sensor reading (Clear value too low)." << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }

        // Step 4: Normalization (RGB 0.0 to 1.0)
        double r_norm = (double)smoothed.rawR / smoothed.rawC;
        double g_norm = (double)smoothed.rawG / smoothed.rawC;
        double b_norm = (double)smoothed.rawB / smoothed.rawC;

        // Step 5: Convert RGB to HSV
        ColorHSV hsv = rgb_to_hsv(r_norm, g_norm, b_norm);
        
        // Convert normalized RGB back to 0-255 range for display (optional)
        int r_255 = static_cast<int>(r_norm * 255.0);
        int g_255 = static_cast<int>(g_norm * 255.0);
        int b_255 = static_cast<int>(b_norm * 255.0);
        
        // Step 6: Enhanced Color Detection Logic using HSV
        std::string detected_color = mapHSVToColor(hsv);

        // Step 7: Instant Output
        std::cout << "Raw C: " << raw.rawC << " | Smoothed C: " << smoothed.rawC
                  << " | RGB (0-255): (" << r_255 << ", " << g_255 << ", " << b_255 << ")"
                  << " | HSV: H=" << round(hsv.h) << ", S=" << round(hsv.s * 100.0) << "%, V=" << round(hsv.v * 100.0) << "%"
                  << " -> Detected Color: **" << detected_color << "**" << std::endl;

        // Pause for 50ms for faster detection rate
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

int main() {
    // Seed the random number generator for the mock data
    srand(time(NULL)); 
    
    try {
        runDetectionLoop();
    } catch (const std::exception& e) {
        std::cerr << "Caught exception: " << e.what() << std::endl;
    }

    return 0;
}
