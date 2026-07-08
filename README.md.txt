Instructions for this assignment  :

1. Assignment 1 has 4 files -
                             1. sensor_monitor.py  - Code for taking sensor values and publishing on mqtt broker, turning on alarm on reaching threshold value.
                             2. config.ini         - config file to change parameters like sampling interval, mqtt topic name,mqtt port, base values of sensors, flask API port. 
                             3. data_file.csv      - Records all readings received.
                             4. sensor_monitor.log - Logging data, alaram status, Mqtt Broker status.
                             5. Output Screenshots-Q.1 (folder) - Has all output screenshots.


To check if code running delete data_file.csv and sensor_monitor.log then, 

Open two CMD windows in one give commands -> cd C:\Program Files\mosquito  - press enter - Changes current working directory to mqtt broker install path.
                                             
                                             mosquitto_sub -h localhost -t sensors/cam1  - Press enter This is where you get our sensor value published as                                                                   
                                                                                           it acts as a local broker.



In seconds CMD give command  ->  cd \Downloads\Assingment\Source Code -> Press enter
                                 
                                 python3 sensor_monitor.py -> Press enter, you will se sensor readings flashing per second on the terminal window,then check      
                                                              output on CMD where you opened Mqtt broker.   