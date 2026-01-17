const ffi = require('ffi-napi');
const ref = require('ref-napi');
const ref_struct = require('ref-struct-napi');

// Define the AGA10STRUCT structure
const AGA10STRUCT = ref_struct({
    lStatus: ref.types.long,
    bForceUpdate: ref.types.bool,
    adMixture: ref.arrayType(ref.types.double, 21), // NUMBEROFCOMPONENTS is 21
    dPb: ref.types.double,
    dTb: ref.types.double,
    dPf: ref.types.double,
    dTf: ref.types.double,
    dMrx: ref.types.double,
    dZb: ref.types.double,
    dZf: ref.types.double,
    dFpv: ref.types.double,
    dDb: ref.types.double,
    dDf: ref.types.double,
    dRhob: ref.types.double,
    dRhof: ref.types.double,
    dRD_Ideal: ref.types.double,
    dRD_Real: ref.types.double,
    dHo: ref.types.double,
    dH: ref.types.double,
    dS: ref.types.double,
    dCpi: ref.types.double,
    dCp: ref.types.double,
    dCv: ref.types.double,
    dk: ref.types.double,
    dKappa: ref.types.double,
    dSOS: ref.types.double,
    dCstar: ref.types.double,
});

// Create a pointer type for AGA10STRUCT
const AGA10STRUCT_ptr = ref.refType(AGA10STRUCT);

// Define the gas component enum
const gascomp = {
    XiC1: 0, XiN2: 1, XiCO2: 2, XiC2: 3, XiC3: 4,
    XiH2O: 5, XiH2S: 6, XiH2: 7, XiCO: 8, XiO2: 9,
    XiIC4: 10, XiNC4: 11, XiIC5: 12, XiNC5: 13, XiNC6: 14,
    XiNC7: 15, XiNC8: 16, XiNC9: 17, XiNC10: 18, XiHe: 19,
    XiAr: 20
};

// Load the shared library
const libaga10 = ffi.Library('../linux/libaga10.so', {
    'AGA10_Init': ['int', []],
    'AGA10_UnInit': ['int', []],
    'SOS': ['double', [AGA10STRUCT_ptr]],
    'Crit': ['double', [AGA10STRUCT_ptr, 'double']],
});

// Export the functions and types
module.exports = {
    libaga10,
    AGA10STRUCT,
    gascomp
};
