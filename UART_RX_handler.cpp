// Code to handle UART RX stream from an ISR on Windows 11 environment

#include <iostream>
#include <string>
#include <atomic>
#include <cstddef>
#include <sstream>
#include "UART_Rx.h"


using namespace std;

string id_pass="";
volatile bool mutex_2=false;  // mutex for ISR and main thread
template <typename T, std::size_t Capacity>
class RingBuffer {
    static_assert(Capacity > 0, "Capacity must be non-zero");
    static_assert((Capacity & (Capacity - 1)) == 0,
                  "Capacity must be a power of two");
 
public:
    RingBuffer() : m_head(0), m_tail(0) {}
 
    RingBuffer(const RingBuffer&) = delete;
    RingBuffer& operator=(const RingBuffer&) = delete;
 
    // Producer side (e.g. ISR). Never blocks.
    // Returns false if full; caller decides how to handle the dropped
    // item (e.g. bump an overrun counter).
    bool push(const T& item) {
        const std::size_t head = m_head.load(std::memory_order_relaxed);
        const std::size_t nextHead = (head + 1) & kMask;
 
        // Acquire: we're about to read a value the consumer last wrote
        // (m_tail), so we need to see its latest update before deciding
        // whether we're full.
        if (nextHead == m_tail.load(std::memory_order_acquire)) {
            return false; // full
        }
 
        m_buffer[head] = item;
 
        // Release: publishes the write to m_buffer[head] before the
        // consumer can observe the new head and read that slot.
        m_head.store(nextHead, std::memory_order_release);
        return true;
    }
 
    // Consumer side (e.g. RTOS task). Never blocks.
    // Returns false if empty.
    bool pop(T& out) {
        const std::size_t tail = m_tail.load(std::memory_order_relaxed);
 
        if (tail == m_head.load(std::memory_order_acquire)) {
            return false; // empty
        }
 
        out = m_buffer[tail];
 
        const std::size_t nextTail = (tail + 1) & kMask;
        m_tail.store(nextTail, std::memory_order_release);
        return true;
    }
 
    bool empty() const {
        return m_head.load(std::memory_order_acquire) ==
               m_tail.load(std::memory_order_acquire);
    }
 
    bool full() const {
        const std::size_t head = m_head.load(std::memory_order_acquire);
        const std::size_t nextHead = (head + 1) & kMask;
        return nextHead == m_tail.load(std::memory_order_acquire);
    }
 
    std::size_t size() const {
        const std::size_t head = m_head.load(std::memory_order_acquire);
        const std::size_t tail = m_tail.load(std::memory_order_acquire);
        // Relies on Capacity being a power of two: unsigned wraparound
        // of (head - tail) is congruent mod 2^N, and masking with
        // (Capacity - 1) reduces that to the correct mod-Capacity count.
        return (head - tail) & kMask;
    }

    T operator[](std::size_t index) const {
        const std::size_t tail = m_tail.load(std::memory_order_acquire);
        return m_buffer[(tail + index) & kMask];
    }
 
    static constexpr std::size_t capacity() { return Capacity; }
 
private:
    static constexpr std::size_t kMask = Capacity - 1;
 
    T m_buffer[Capacity];
    std::atomic<std::size_t> m_head; // next write index, owned by producer
    std::atomic<std::size_t> m_tail; // next read index, owned by consumer
};

// Buffer capacity must be a power of two — 64 bytes here.
static RingBuffer<uint8_t, 64> uartRxBuffer;
class ISR;
class UART_ISR : public ISR {
      private:
       string UARTRX_data="";
       
     public:  
      UART_ISR(){
           cout<<"UART ISR called....";
     }
     void set_uart_isr(ISR& isr) { // function to set UART ISR
          isr.UART_Tx(true);
          
          mutex_2 = true;
          while(mutex_2){
              UARTRX_data = "Tanishq p@ssword";
              cout<<"STRING:"<<UARTRX_data<<endl;
              mutex_2 = false;
          }
         uint8_t i=0;
          cout<<"set UART ISR called...."<<endl;
          cout<<"Character received "<<tx_data<<endl;     
         while(isr.tx_data[i] != '\0'){ // loop until null character is found  
          uartRxBuffer.push(static_cast<char>(isr.tx_data[i])); // push first character to buffer
          cout<<"Character received "<<static_cast<char>(isr.tx_data[i])<<endl;  
          i++; // increment index
        }  
       
    }   
    ~UART_ISR(){
        cout<<"UART ISR destroyed....";
    }

};
class credentials { // class to get credentials from UART RX stream
      
    private: 
         string ID="";  // variable to store ID
         string PASS=""; // variable to store password
        
       void  set_creds(){ // function to get credentials from UART RX stream
            //concat. string with 2 spaces
            string id_pass="";
            uint8_t ch;
            bool mutex_1=true;
           
           while(mutex_1 && !mutex_2){   // putting condition for mutexes - if ISR mutex is free allow to get string data 
             while (uartRxBuffer.pop(ch))
            {   
                cout<<"Character received "<<static_cast<char>(ch)<<endl;
                id_pass.push_back(static_cast<char>(ch));
            }
            size_t pos = id_pass.find(' '); //find first space in the string  
            cout<<"ID and Password received from UART RX stream: "<<id_pass<<endl;
            ID = id_pass.substr(0, pos); //get substring from start to first space
            
            PASS = id_pass.substr(pos + 1);//get substring from first space to end
            mutex_1=false; // set mutex to false to exit the loop

        }
    }
      public:
      credentials(){
           
            cout<<"Credentials called...."; 
        
        }
      void get_creds(){ // function to set credentials from UART RX stream
            set_creds();
                 
            
        }   
        string get_id(){
            return ID;
        }
        string get_pass(){
            return PASS;
            
        }  
        ~credentials(){
            cout<<"Credentials destroyed...."; 
        } 
    };  



int main()
{

   while (1){ 
    ISR isr;
    isr.UART_Tx(true);
    UART_ISR uart_hndlr;
    uart_hndlr.set_uart_isr(isr);
    credentials cred;
    cred.get_creds();
    string id;
    id=cred.get_id();
    string pass;
    pass=cred.get_pass();
    cout<<"ID: "<<id<<endl;
    cout<<"Password: "<<pass<<endl;
   }
    return 0;
}
