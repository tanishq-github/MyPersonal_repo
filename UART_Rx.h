#include <iostream>
#include <thread>
#include <chrono>
#include <string>
using namespace std;
extern volatile bool mutex_2;
class UART_ISR;
class ISR{
    
    private:
        string tx_data="";
    public:
      ISR(){
        cout<<"Transmitting data...."<<endl;
    }   
     void UART_Tx(bool state){ 
            this_thread::sleep_for(std::chrono::seconds(2));
            mutex_2 = true;
            while(mutex_2){
                tx_data = "Tanishq p@ssword";
                cout<<"STRING:"<<tx_data<<endl;
                mutex_2 = false;
            }      
        }
        ~ISR(){
            cout<<"ISR destroyed....";
        }
        friend class UART_ISR;
};
