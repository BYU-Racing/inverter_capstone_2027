// MARK: #defines

#pragma once

#define FREQ_HZ 20000.0f
#define INV_MODULATION_MAX 0.8f

#define K_T_EMRAX_228_N_M_PER_A 0.88f                      // Torque constant for Emrax 228 in N*m/A
#define MAX_AMPS 150.0f                                    // Maximum current in Amps
#define MAX_TORQUE_NM (K_T_EMRAX_228_N_M_PER_A * MAX_AMPS) // Maximum torque in N*m