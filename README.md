# Temperature Monitor (ROS 2 C++ Project)

Ez a ROS 2 csomag egy egyszerű hőmérséklet-érzékelő adatfeldolgozását mutatja be.
Tartalmaz két C++ node-ot: egy **Publisher**-t a szimulált szenzor adatok küldéséhez és egy **Subscriber**-t az adatok fogadásához és feldolgozásához.

## Build menete

A csomag fordítása a ROS 2 munkaterületen (`~/ros2_ws`) belül történik:

1.  Helyezkedj el a munkaterület gyökerében:
    ```bash
    cd ~/ros2_ws
    ```
2.  Futtasd a `colcon build` parancsot a csomagra korlátozva:
    ```bash
    colcon build --packages-select temperature_monitor
    ```
3.  Forrásold a környezetet:
    ```bash
    source install/setup.bash
    ```

## Futtatás

Indítsd el mindkét node-ot a launch fájllal:

```bash
ros2 launch temperature_monitor temp_monitor.launch.py

## 🌐 Node-Topic Kapcsolatok (ROS Graph)

A rendszer egy publisher és egy subscriber node-ból áll, akik a `/temperature` topic-on keresztül kommunikálnak.

```mermaid
graph TD
    subgraph temperature_monitor_pkg
        A[temp_publisher]
        B[temp_subscriber]
    end
    
    A -->|/temperature (std_msgs/msg/Float64)| B
    
    style A fill:#4CAF50,color:#fff,stroke:#333
    style B fill:#FF9800,color:#fff,stroke:#333