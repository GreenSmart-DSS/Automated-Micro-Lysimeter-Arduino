# Calibration Protocol

This document outlines the standard procedure used to calibrate the load cells of the automated micro-lysimeter. Precise calibration is critical for the accurate measurement of hour weight changes associated with reference evapotranspiration (ET).

## Equipment Required
* Fully assembled micro-lysimeter (4x 50kg load cells, HX711 amplifier, Arduino board)
* Standard precision calibration weights: **2 kg, 5 kg, 7 kg, and 10 kg**

## Step-by-Step Calibration Procedure

### 1. Install Load Cells
Ensure that all four load cells are firmly mounted to the rigid iron frame and correctly wired to the HX711 module via the custom 3D-printed mounts. The physical platform must be completely level and stable to distribute the weight evenly across all four sensors.

### 2. Apply Zero Load
Clear the lysimeter container completely. Remove all soil, grass, water, or any extraneous objects from the weighing platform. Ensure there is no environmental interference (e.g., wind or physical contact) acting on the setup.

### 3. Perform Tare Operation
Power on the system and run the initialization code. Trigger the tare operation (via the hardware push button or software command) to set the current zero-load state as the baseline. The system should now read exactly `0.000 kg`.

### 4. Apply Standard Weights
Carefully and steadily place the standard precision weights onto the center of the lysimeter platform. To ensure linearity and accuracy across the measurement range, the following weights are applied sequentially:
* Apply the **2 kg** standard weight and observe the raw output.
* Remove the weight, verify the system returns to zero, then apply the **5 kg** standard weight.
* Remove the weight, verify the zero, then apply the **7 kg** standard weight.

*(Note: Weights must be placed gently to prevent dynamic shock or permanent deformation to the load cells.)*

### 5. Estimate Calibration Factor
Using the raw digital values obtained from the HX711 during the application of the known weights, calculate the ratio between the raw data and the actual mass. Fine-tune this ratio in the software until the digital output perfectly matches the applied standard weights across all test points.

---

## Final Calibration Result
After performing the above procedure and cross-verifying with the 2 kg, 5 kg, 7 kg, and 10 kg standard weights, the final reliable calibration factor for this specific hardware configuration was determined. 

**Calculated Calibration Factor:**
```cpp
calibration_factor = 22616.0;