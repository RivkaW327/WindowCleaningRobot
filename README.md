# Autonomous Window Cleaning Robot

This project presents the development of an autonomous window-cleaning robot, built using two ESP32 controllers that communicate with each other over WiFi. The robot is designed to clean both interior and exterior windows — including hard-to-reach surfaces — using a combination of DC motors for movement, electromagnets for adhesion, distance sensors for edge detection, and a water pump for the cleaning process.

Development focused on full synchronization between system components: activating the electromagnets before movement, monitoring water levels, controlling the pump at the correct timing, and navigating the robot along a planned path that covers the entire surface area. Additionally, a web interface was implemented to allow real-time remote control using a WebServer and WebSockets.

The system is suitable for home, commercial, and institutional use — from private apartments to high-rise office buildings — offering an efficient, safe, and smart solution for cleaning windows at height.

## Key Components
- Two ESP32 controllers (coordination and communication)  
- DC motors for locomotion  
- Electromagnets for window adhesion  
- Distance sensors for fall prevention  
- Water pump + water-level sensor  
- Web interface for remote control and monitoring  

The project demonstrates integration of hardware, wireless communication, motor control, and real-time software, addressing practical challenges such as synchronization, timing, and system stability.


## System Diagrams

### 🧭 Cleaning Flowchart
The robot follows this cleaning procedure:

1. Activate electromagnets  
2. Start motors  
3. Check if there is water in the tank  
   - If no → request water refill  
4. Activate the pump for several seconds  
5. Spray water evenly across the window  
6. Check if the robot reached the top  
   - If yes → rotate 90° and move down  
   - If no → continue until reaching the top  
7. During downward movement:  
   - If bottom is reached → finish cleaning  
   - Otherwise → continue moving down  

flowchart TD

A[Activate electromagnets] --> B[Start motors]
B --> C{Water in tank?}

C -- No --> C1[Request water refill]
C -- Yes --> D[Activate pump for several seconds]

D --> E[Spray water evenly]
E --> F{Reached top of window?}

F -- No --> E
F -- Yes --> G[Rotate 90° and move down]

G --> H{Reached bottom?}

H -- Yes --> I[Finish cleaning]
H -- No --> G

---

### 🧱 System Block Diagram

#### Left ESP32 Controller  
- 2× Electromagnets  
- 2× DC Motors  
- 2× Distance Sensors  
- Water Pump  
- Water-Level Sensor  

#### Communication  
- **ESP32 ⇆ ESP32** (WiFi link)  

#### Right ESP32 Controller  
- 2× Electromagnets  
- 2× DC Motors  
- 2× Distance Sensors  
- Water Pump  
- Water-Level Sensor  

flowchart LR

subgraph Left_ESP32 [Left ESP32 Controller]
    L1[2× Electromagnets]
    L2[2× DC Motors]
    L3[2× Distance Sensors]
    L4[Water Pump]
    L5[Water-Level Sensor]
end

subgraph Right_ESP32 [Right ESP32 Controller]
    R1[2× Electromagnets]
    R2[2× DC Motors]
    R3[2× Distance Sensors]
    R4[Water Pump]
    R5[Water-Level Sensor]
end

Left_ESP32 <-- WiFi --> Right_ESP32

---

*A schematic diagram (electrical wiring) is also included in the repository.*
<img width="1077" height="682" alt="image" src="https://github.com/user-attachments/assets/4a3a1529-c06f-494d-9cd6-8c49502dcf89" />
