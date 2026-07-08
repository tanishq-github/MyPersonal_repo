// Build a C++ class that mimics manipulating a hardware status/control register (like you'd see in a peripheral's CR/SR register) using only bitwise operations — no /, %, or arithmetic shortcuts where a bit op would do.

#include <iostream>
#include <string>
#include <bitset>
#include <cstdint>

using namespace std;

class ctrl_reg {
    private:
        struct {
            uint8_t intr1;
            uint8_t intr2;
            uint8_t mode;
            uint8_t dsp;
            uint8_t wtchdg;
            uint8_t carry;
            uint8_t sleep;
            uint8_t reserved;
            uint8_t clkdiv;
            uint8_t thumb;
        } reg;
        public:
         ctrl_reg(){ cout << "ctrl_reg constructor called" << endl; }
        void set_pssr(uint8_t field, uint8_t bit) {
                   
             reinterpret_cast<uint8_t*>(&reg)[field] = bit;          
            }
            void count_set_bits(){
                
            }
};

int main() {
    ctrl_reg pssr;
    pssr.set_pssr(0,1); // Example of setting a bit in the register
    pssr.set_pssr(1,1);
    pssr.set_pssr(2,3);
    pssr.set_pssr(3,0);
    pssr.set_pssr(4,1);
    pssr.set_pssr(5,0); // Example of setting a bit in the register
    pssr.set_pssr(6,0);
    pssr.set_pssr(7,1);
    pssr.set_pssr(8,2);
    pssr.set_pssr(9,2);
    // Example usage of the ctrl_reg class would go here
    // For instance, setting and clearing bits, reading status, etc.

    return 0;
}