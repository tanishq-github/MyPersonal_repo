#include <iostream>
#include <thread>
#include <chrono>


volatile bool mutex_2;
class UART_ISR;
class ISR{
    
    private:
         string tx_data="";
    public:
         
     void UART_Tx(){ 
            this_thread::sleep_for(std::chrono::seconds(2));
            mutex_2 = true;
            while(mutex_2){
                tx_data = "Tanishq p@ssword";
                mutex_2 = false;
            }      
        }
        friend class UART_ISR;
};
