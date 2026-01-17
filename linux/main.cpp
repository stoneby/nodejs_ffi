#include "aga10.h"
#include <iostream>
#include <iomanip>

// Function to print the contents of the AGA10STRUCT
void print_results(AGA10STRUCT* data) {
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Calculation Results:" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Status: " << data->lStatus << std::endl;
    std::cout << "Speed of Sound: " << data->dSOS << " m/s" << std::endl;
    std::cout << "Isentropic Exponent: " << data->dKappa << std::endl;
    std::cout << "Critical Flow Factor C*: " << data->dCstar << std::endl;
    std::cout << "Molar Mass: " << data->dMrx << " g/mol" << std::endl;
    std::cout << "Compressibility (base): " << data->dZb << std::endl;
    std::cout << "Compressibility (flowing): " << data->dZf << std::endl;
    std::cout << "Supercompressibility: " << data->dFpv << std::endl;
    std::cout << "Molar Density (base): " << data->dDb << " mol/dm^3" << std::endl;
    std::cout << "Molar Density (flowing): " << data->dDf << " mol/dm^3" << std::endl;
    std::cout << "Mass Density (base): " << data->dRhob << " kg/m^3" << std::endl;
    std::cout << "Mass Density (flowing): " << data->dRhof << " kg/m^3" << std::endl;
    std::cout << "Ideal Gas Relative Density: " << data->dRD_Ideal << std::endl;
    std::cout << "Real Gas Relative Density: " << data->dRD_Real << std::endl;
    std::cout << "Ideal Gas Enthalpy: " << data->dHo << " J/kg" << std::endl;
    std::cout << "Real Gas Enthalpy: " << data->dH << " J/kg" << std::endl;
    std::cout << "Real Gas Entropy: " << data->dS << " J/kg-K" << std::endl;
    std::cout << "Ideal Gas Cp: " << data->dCpi << " J/kg-K" << std::endl;
    std::cout << "Real Gas Cp: " << data->dCp << " J/kg-K" << std::endl;
    std::cout << "Real Gas Cv: " << data->dCv << " J/kg-K" << std::endl;
    std::cout << "Ratio of Specific Heats (Cp/Cv): " << data->dk << std::endl;
    std::cout << "----------------------------------------" << std::endl;
}


int main() {
    std::cout << "Initializing AGA10 library..." << std::endl;
    int result = AGA10_Init();
    if (result == AGA10_INITIALIZED) {
        std::cout << "AGA10 library initialized successfully." << std::endl;
    } else {
        std::cout << "Failed to initialize AGA10 library. Error code: " << result << std::endl;
        return 1;
    }

    // Create and initialize the AGA10STRUCT
    AGA10STRUCT aga10_data;
    aga10_data.lStatus = 0;
    aga10_data.bForceUpdate = true;
    aga10_data.dPb = 101325.0; // 1 atm
    aga10_data.dTb = 288.15;   // 15 C
    aga10_data.dPf = 4000000.0; // 4 MPa
    aga10_data.dTf = 283.15;   // 10 C

    // Set the gas composition (example from the original code)
    for (int i = 0; i < NUMBEROFCOMPONENTS; ++i) {
        aga10_data.adMixture[i] = 0.0;
    }
    aga10_data.adMixture[XiC1] = 0.906724;
    aga10_data.adMixture[XiN2] = 0.031284;
    aga10_data.adMixture[XiCO2] = 0.004676;
    aga10_data.adMixture[XiC2] = 0.045279;
    aga10_data.adMixture[XiC3] = 0.00828;
    aga10_data.adMixture[XiIC4] = 0.001037;
    aga10_data.adMixture[XiNC4] = 0.001563;
    aga10_data.adMixture[XiIC5] = 0.000321;
    aga10_data.adMixture[XiNC5] = 0.000443;
    aga10_data.adMixture[XiNC6] = 0.000393;

    // Call the SOS function
    std::cout << "\nCalling SOS function..." << std::endl;
    double sos_result = SOS(&aga10_data);
    std::cout << "SOS function returned: " << sos_result << " m/s" << std::endl;
    print_results(&aga10_data);

    // Call the Crit function
    std::cout << "\nCalling Crit function..." << std::endl;
    double crit_result = Crit(&aga10_data, 0.0);
    std::cout << "Crit function returned: " << crit_result << std::endl;
    print_results(&aga10_data);

    std::cout << "\nUn-initializing AGA10 library..." << std::endl;
    AGA10_UnInit();
    std::cout << "AGA10 library un-initialized." << std::endl;

    return 0;
}