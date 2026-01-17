const aga10 = require('./build/Release/aga10.node');
const assert = require('assert');

// Helper to print results (similar to the C++ test case)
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

console.log('Initializing AGA10 library...');
const initResult = aga10.AGA10_Init();
assert.strictEqual(initResult, 9001, 'AGA10_Init should return 9001');
console.log('AGA10 library initialized successfully.');

const aga10_data = {
    lStatus: 0,
    bForceUpdate: true,
    dPb: 101325.0,
    dTb: 288.15,
    dPf: 4000000.0,
    dTf: 283.15,
    adMixture: Array(21).fill(0)
};

// Set the gas composition (example from the original code)
aga10_data.adMixture[0] = 0.906724; // XiC1
aga10_data.adMixture[1] = 0.031284; // XiN2
aga10_data.adMixture[2] = 0.004676; // XiCO2
aga10_data.adMixture[3] = 0.045279; // XiC2
aga10_data.adMixture[4] = 0.00828;  // XiC3
aga10_data.adMixture[10] = 0.001037; // XiIC4
aga10_data.adMixture[11] = 0.001563; // XiNC4
aga10_data.adMixture[12] = 0.000321; // XiIC5
aga10_data.adMixture[13] = 0.000443; // XiNC5
aga10_data.adMixture[14] = 0.000393; // XiNC6


console.log('\nCalling SOS function...');
const sosOutput = aga10.SOS(aga10_data);
console.log('SOS function returned object:');
printResults(sosOutput);
// Update aga10_data with the results from SOS call for subsequent Crit call
Object.assign(aga10_data, sosOutput);


console.log('\nCalling Crit function...');
const critOutput = aga10.Crit(aga10_data, 0.0); // dPlenumVelocity is 0.0 for this example
console.log('Crit function returned object:');
printResults(critOutput);
// Update aga10_data with the results from Crit call if needed further
Object.assign(aga10_data, critOutput);


console.log('\nUn-initializing AGA10 library...');
const unInitResult = aga10.AGA10_UnInit();
assert.strictEqual(unInitResult, 0, 'AGA10_UnInit should return 0');
console.log('AGA10 library un-initialized successfully.');

console.log('\nAll N-API tests passed!');