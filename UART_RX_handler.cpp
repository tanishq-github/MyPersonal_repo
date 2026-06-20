// Code to handle UART RX stream from an ISR on Windows 11 environment

#include <iostream>
#include <string>
#include <atomic>
#include <cstddef>
#include <sstream>
#include <UART_Rx.h>


using namespace std;

string id_pass="";
extern volatile bool mutex_2=false;  // mutex for ISR and main thread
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
       void set_uart_isr(){
         uint8_t i=0;
         while(tx_data[i] != '\0'){ // loop until null character is found  
          uartRxBuffer.push(tx_data[i]); // push first character to buffer  
          i++; // increment index
        }  
    }   

};
class credentials { // class to get credentials from UART RX stream
      private: 
         string ID="";  // variable to store ID
         string PASS=""; // variable to store password
        credentials(){
           
            cout<<"Credentials called...."; 
        
        }
        string get_creds(){ // function to get credentials from UART RX stream
            //concat. string with 2 spaces
            string id_pass="";
            uint8_t ch;
            bool mutex_1=true;
           while(mutex_1 && !mutex_2){   // putting condition for mutexes - if ISR mutex is free allow to get string data 
             while (uartRxBuffer.pop(ch))
            {
                id_pass.push_back(static_cast<char>(ch));
            }
            size_t pos = id_pass.find(' '); //find first space in the string  
            ID = id_pass.substr(0, pos); //get substring from start to first space
            PASS = id_pass.substr(pos + 1);//get substring from first space to end
        }
    }
      public:
        void set_creds(string id,string pass){ // function to set credentials from UART RX stream
            
            ID=id;// set ID
            PASS=pass;// set password       
            
        }   
};  


void main()
{

    



}
