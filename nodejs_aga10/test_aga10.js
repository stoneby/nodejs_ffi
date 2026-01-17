const { libaga10, AGA10STRUCT, gascomp } = require('./aga10_wrapper');
const ref = require('ref-napi');

// Function to print the contents of the AGA10STRUCT
function printResults(data) {
    console.log("----------------------------------------");
    console.log("Calculation Results:");
    console.log("----------------------------------------");
    console.log(`Status: ${data.lStatus}`);
    console.log(`Speed of Sound: ${data.dSOS.toFixed(6)} m/s`);
    console.log(`Isentropic Exponent: ${data.dKappa.toFixed(6)}`);
    console.log(`Critical Flow Factor C*: ${data.dCstar.toFixed(6)}`);
    console.log(`Molar Mass: ${data.dMrx.toFixed(6)} g/mol`);
    console.log(`Compressibility (base): ${data.dZb.toFixed(6)}`);
    console.log(`Compressibility (flowing): ${data.dZf.toFixed(6)}`);
    console.log(`Supercompressibility: ${data.dFpv.toFixed(6)}`);
    console.log(`Molar Density (base): ${data.dDb.toFixed(6)} mol/dm^3`);
    console.log(`Molar Density (flowing): ${data.dDf.toFixed(6)} mol/dm^3`);
    console.log(`Mass Density (base): ${data.dRhob.toFixed(6)} kg/m^3`);
    console.log(`Mass Density (flowing): ${data.dRhof.toFixed(6)} kg/m^3`);
    console.log(`Ideal Gas Relative Density: ${data.dRD_Ideal.toFixed(6)}`);
    console.log(`Real Gas Relative Density: ${data.dRD_Real.toFixed(6)}`);
    console.log(`Ideal Gas Enthalpy: ${data.dHo.toFixed(6)} J/kg`);
    console.log(`Real Gas Enthalpy: ${data.dH.toFixed(6)} J/kg`);
    console.log(`Real Gas Entropy: ${data.dS.toFixed(6)} J/kg-K`);
    console.log(`Ideal Gas Cp: ${data.dCpi.toFixed(6)} J/kg-K`);
    console.log(`Real Gas Cp: ${data.dCp.toFixed(6)} J/kg-K`);
    console.log(`Real Gas Cv: ${data.dCv.toFixed(6)} J/kg-K`);
    console.log(`Ratio of Specific Heats (Cp/Cv): ${data.dk.toFixed(6)}`);
    console.log("----------------------------------------");
}

console.log("Initializing AGA10 library...");
const initResult = libaga10.AGA10_Init();
if (initResult === 9001) { // AGA10_INITIALIZED
    console.log("AGA10 library initialized successfully.");

    // Create and initialize the AGA10STRUCT
    const aga10_data = new AGA10STRUCT();
    aga10_data.lStatus = 0;
    aga10_data.bForceUpdate = true;
    aga10_data.dPb = 101325.0; // 1 atm
    aga10_data.dTb = 288.15;   // 15 C
    aga10_data.dPf = 4000000.0; // 4 MPa
    aga10_data.dTf = 283.15;   // 10 C

    // Set the gas composition (example from the original code)
    for (let i = 0; i < 21; ++i) { // NUMBEROFCOMPONENTS is 21
        aga10_data.adMixture[i] = 0.0;
    }
    aga10_data.adMixture[gascomp.XiC1] = 0.906724;
    aga10_data.adMixture[gascomp.XiN2] = 0.031284;
    aga10_data.adMixture[gascomp.XiCO2] = 0.004676;
    aga10_data.adMixture[gascomp.XiC2] = 0.045279;
    aga10_data.adMixture[gascomp.XiC3] = 0.00828;
    aga10_data.adMixture[gascomp.XiIC4] = 0.001037;
    aga10_data.adMixture[gascomp.XiNC4] = 0.001563;
    aga10_data.adMixture[gascomp.XiIC5] = 0.000321;
    aga10_data.adMixture[gascomp.XiNC5] = 0.000443;
    aga10_data.adMixture[gascomp.XiNC6] = 0.000393;

    // Get a pointer to the struct
    const aga10_data_ptr = ref.alloc(AGA10STRUCT, aga10_data);

    // Call the SOS function
    console.log("\nCalling SOS function...");
    const sosResult = libaga10.SOS(aga10_data_ptr);
    console.log(`SOS function returned: ${sosResult.toFixed(6)} m/s`);
    printResults(aga10_data_ptr.deref());

    // Call the Crit function
    console.log("\nCalling Crit function...");
    const critResult = libaga10.Crit(aga10_data_ptr, 0.0);
    console.log(`Crit function returned: ${critResult.toFixed(6)}`);
    printResults(aga10_data_ptr.deref());

    console.log("\nUn-initializing AGA10 library...");
    libaga10.AGA10_UnInit();
    console.log("AGA10 library un-initialized.");

} else {
    console.log(`Failed to initialize AGA10 library. Error code: ${initResult}`);
}
