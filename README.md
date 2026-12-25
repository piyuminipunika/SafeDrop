# SafeDrop
### Smart Secure Storage & Locker Management System

**Secure Your Belongings. Enjoy Your Journey.**

## 1. Project Overview

SafeDrop is an IoT-based Smart Secure Storage and Locker Management System designed to provide convenient, reliable, and intelligent storage facilities for personal belongings.

The system integrates embedded hardware, ESP32 microcontrollers, camera technology, electronic locking mechanisms, and backend communication to create a smart and scalable locker solution.

Unlike conventional lockers, SafeDrop aims to provide intelligent access control, camera-based monitoring, remote management, and power-efficient operation.

The system is designed to support multiple real-world applications, including tourist destinations, beaches, apartment complexes, shopping malls, railway stations, bus terminals, public spaces, and other locations where secure temporary storage is required.

The long-term vision is to establish a network of smart lockers that allows users to locate, reserve, access, and manage storage facilities through a web or mobile application.

---
<img width="500" height="400" alt="prototype" src="https://github.com/user-attachments/assets/017f0737-dd5f-43e9-ae74-8aa556e42af4" />


## 2. Problem Statement

People frequently need a safe place to store their personal belongings while engaging in daily activities, travelling, shopping, or visiting public places.

For example:

- Tourists visiting beaches need a secure place to store their phones, wallets, cameras, and other valuables while swimming.
- Travellers need temporary luggage storage facilities at railway stations and bus terminals.
- Apartment residents require secure storage facilities for personal belongings and deliveries.
- Shoppers need temporary storage facilities while shopping in crowded commercial areas.

Traditional lockers often provide limited monitoring, manual management, and limited remote accessibility.

SafeDrop aims to address these challenges through an intelligent, IoT-enabled storage solution.

---

## 3. Project Objectives

- Develop an intelligent locker system using embedded technology.
- Implement secure electronic locking and access control.
- Integrate camera-based monitoring.
- Establish communication between embedded devices and a backend server.
- Enable remote locker monitoring and management.
- Implement power optimization techniques for battery-powered operation.
- Develop a scalable architecture supporting multiple locker units.
- Expand the system for tourism, residential, commercial, and public applications.

---

## 4. Key Features

### 4.1 Smart Electronic Locking
- Electronic door locking mechanism.
- Microcontroller-based lock control.
- Secure locker access management.

### 4.2 Camera-Based Monitoring
- ESP32-CAM integration.
- Image capture for security monitoring.
- Image transmission to the backend server.
- Potential for advanced visual authentication in future versions.

### 4.3 IoT Connectivity
- Wi-Fi-based communication.
- Backend API integration.
- Remote device communication.
- Support for centralized locker management.

### 4.4 User Interaction
- Display-based user interaction.
- Push-button functionality.
- Support for future QR code and OTP-based access.

### 4.5 Power Management
- Battery-powered operation.
- Deep sleep functionality.
- Reduced power consumption during inactive periods.
- Support for external power supply options.

### 4.6 Scalable Locker Management
- Multiple locker unit support.
- Centralized monitoring.
- Locker availability management.
- Future reservation and booking capabilities.

---

## 5. Target Applications

SafeDrop is designed as a multi-purpose storage solution that can be deployed in different environments.

### 5.1 Tourism and Beach Areas

Tourists visiting beaches and coastal destinations often need a safe place to store their personal belongings while participating in recreational activities.

SafeDrop can provide secure temporary storage for:
- Mobile phones.
- Wallets and personal accessories.
- Cameras.
- Bags and other belongings.

Potential deployment locations include beaches, surfing areas, water sports facilities, and coastal tourist destinations.

### 5.2 Tourist Attractions and Travel Destinations

The system can provide temporary luggage storage facilities for tourists visiting historical sites, parks, museums, and other tourist attractions.

### 5.3 Railway Stations and Bus Terminals

Travellers can temporarily store their luggage while waiting for transportation or exploring nearby locations.

### 5.4 Shopping Malls and Commercial Centres

Customers can securely store shopping bags and personal belongings while enjoying shopping activities.

### 5.5 Apartment Complexes and Residential Buildings

SafeDrop can be integrated into apartment complexes to provide secure storage for residents, visitors, and parcel deliveries.

### 5.6 Public and Recreational Facilities

Other potential applications include:
- Public parks.
- Sports complexes.
- Swimming pools.
- Universities and educational institutions.
- Fitness centres.
- Event venues.

---
## 🎥 Project Demonstrations

<table>
  <tr>
    <th width="50%">🔐 Hardware Demonstration</th>
    <th width="50%">💻 Website Demonstration</th>
  </tr>
  <tr>
    <td align="center">

https://github.com/user-attachments/assets/03dc1bad-8465-420a-adb1-aecdcccde0e1

</td>
    <td align="center">

https://github.com/user-attachments/assets/2efa42be-e95e-4b6e-b50c-ddb156358738

</td>
  </tr>
  <tr>
    <td align="center">Smart Locker Operation</td>
    <td align="center">Web-Based Management Dashboard</td>
  </tr>
</table>


## 6. System Architecture

The proposed system consists of three major layers.

### 6.1 Hardware Layer

The hardware layer is responsible for physical locker operation and data acquisition.

Main components:
- ESP32 microcontroller.
- ESP32-CAM module.
- Electronic locking mechanism.
- Display module.
- Push button.
- Battery and power supply circuit.
- Supporting electronic components.

### 6.2 Embedded Software Layer

The embedded software controls the hardware and manages system operations.

Main responsibilities:
- Device initialization.
- Electronic lock control.
- Camera operation.
- User input handling.
- Backend communication.
- Power management.
- Deep sleep operation.

### 6.3 Backend and Application Layer

The backend and application layer manage communication, storage, and user interaction.

Proposed capabilities:
- Device registration and communication.
- Image reception and storage.
- Locker status monitoring.
- User authentication.
- Locker reservation management.
- Centralized administration.
- Future mobile application integration.

---

## 7. Technologies and Tools

| Category | Technology |
|---|---|
| Microcontroller | ESP32 |
| Camera Module | ESP32-CAM |
| Programming Language | C/C++ |
| Development Environment | Visual Studio Code |
| Firmware Framework | PlatformIO / Arduino Framework |
| Wireless Communication | Wi-Fi |
| Backend Communication | REST API |
| Version Control | Git |
| Repository Hosting | GitHub |

---

## 8. Working Principle

The general operating process of the SafeDrop system is as follows:

1. The ESP32 initializes the connected hardware components.
2. The system establishes communication with the backend server through Wi-Fi.
3. The user interacts with the locker through the available interface.
4. The electronic locking mechanism is controlled by the embedded controller.
5. The camera captures images when required.
6. Captured images can be transmitted to the backend for storage and monitoring.
7. The system manages its power consumption using suitable power management techniques.
8. In future versions, users will be able to reserve and access lockers through a mobile or web application.

---

## 9. Proposed Future Development

SafeDrop is designed with scalability and future improvements in mind.

### 9.1 Advanced Authentication
- QR code-based locker access.
- OTP verification.
- Face recognition integration.
- Secure user authentication.

### 9.2 Mobile Application
- Nearby locker discovery.
- Locker availability checking.
- Online reservation.
- Digital access credentials.
- Booking history.

### 9.3 Payment Integration
- Online payment facilities.
- Time-based locker rental.
- Automated payment confirmation.
- Digital receipts.

### 9.4 Multi-Location Locker Network
- Multiple locker station management.
- Centralized backend.
- Location-based locker discovery.
- Real-time availability monitoring.

### 9.5 Advanced Monitoring
- Real-time notifications.
- Locker usage analytics.
- Device health monitoring.
- Battery status monitoring.
- Maintenance alerts.

### 9.6 Improved Power Management
- Solar-powered charging options.
- Improved battery monitoring.
- Advanced low-power operation.

---

## 10. Proposed System Development Phases

| Phase | Description |
|---|---|
| Phase 1 | Development of the initial smart locker prototype |
| Phase 2 | Embedded hardware and camera integration |
| Phase 3 | Backend communication and image management |
| Phase 4 | Power optimization and system testing |
| Phase 5 | Multi-locker management |
| Phase 6 | Mobile application and user reservation system |
| Phase 7 | Deployment in tourism and public locations |

---

## 11. Repository Structure

```text
SafeDrop/
│
├── firmware/
│   ├── src/
│   ├── include/
│   └── platformio.ini
│
├── camera/
│   └── ESP32-CAM/
│
├── backend/
│   └── API-integration/
│
├── hardware/
│   ├── circuit-diagrams/
│   └── PCB-design/
│
├── documentation/
│   ├── project-report/
│   └── system-architecture/
│
└── README.md
```

*Note: The repository structure may be updated according to the actual implementation.*

---

## 12. Project Status

**Development Status: In Progress**

The initial smart locker prototype is being developed using ESP32-based embedded hardware and camera integration.

Current development focuses on embedded device operation, electronic locking, camera functionality, backend communication, and power optimization.

The multi-location locker network, tourism platform, mobile application, and advanced authentication features are proposed future developments.

---

## 13. Potential Impact

SafeDrop aims to improve the convenience and security of temporary storage facilities in public and private environments.

By combining embedded systems, IoT connectivity, and centralized locker management, the project has the potential to support smarter tourism infrastructure, residential facilities, and commercial environments.

The long-term goal is to develop a scalable smart storage network that allows people to safely store their belongings and enjoy their activities without unnecessary concerns about their personal items.

---
## 14. Team
<img width="1536" height="1152" alt="team" src="https://github.com/user-attachments/assets/e718a05c-00f1-4392-8b04-52f260c2603e" />


## 15. License

This project is developed for academic, educational, and research purposes. Licensing terms can be defined when the project is prepared for wider distribution.

---

**SafeDrop – Secure Storage for a Smarter World.**
