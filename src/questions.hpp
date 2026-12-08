
#include <vector>
#include <string>

struct Question {
    int points;
    std::string question;
    std::string right;
    std::vector<std::string> wrong;
};

const std::vector<Question> easy = {
    {
		1,
		"Which of these robots has actually driven on Mars?",
		"Perseverance",
		{"WALL-E", "R2-D2", "Optimus Prime"}
    },
    {
        1,
        "The word 'robot' comes from a 1920s play. In Czech, what did the original word mean?",
        "Forced labor",
        {"Iron servant", "Mechanical man", "Artificial brain"}
    },
    {
        1,
        "What is the voltage of a standard AA battery?",
        "1.5 V",
        {"3 V", "5 V", "9 V"}
    },
    {
        1,
        "Which unit measures electric current?",
        "Ampere",
        {"Volt", "Watt", "Ohm"}
    },
    {
        1,
        "What usually happens if you connect an LED straight to a 9 V battery with no resistor?",
        "It burns out almost instantly",
        {"It shines extra bright and lasts longer", "Nothing, LEDs accept any voltage", "It changes color"}
    },
    {
        1,
        "What does a resistor do in a circuit?",
        "Limits the current",
        {"Stores electric charge", "Increases the voltage", "Generates electricity"}
    },
    {
        1,
        "Which is the most common beginner-friendly 3D printing filament?",
        "PLA",
        {"PWM", "PCB", "PLC"}
    },
    {
        1,
        "What is serving this quiz to your phone right now?",
        "A small ESP32 microcontroller",
        {"A cloud server in the US", "The school's main server", "Your own phone"}
    }
};

const std::vector<Question> medium = {
    {
        2,
        "Which sensor lets a robot measure the distance to a wall without touching it?",
        "Ultrasonic sensor",
        {"Thermistor", "Gyroscope", "Potentiometer"}
    },
    {
        2,
        "What does PWM stand for?",
        "Pulse Width Modulation",
        {"Power Wave Modulation", "Pulse Wave Motor", "Phase Width Management"}
    },
    {
        2,
        "What does a LIDAR sensor use to measure distance?",
        "Laser light pulses",
        {"Sound waves", "Radio waves", "Magnetic fields"}
    },
    {
        2,
        "A small gear drives a big gear. What do you get at the big gear?",
        "More torque, less speed",
        {"More speed, less torque", "More speed and more torque", "The same speed and torque"}
    },
    {
        2,
        "Why do motors usually need a driver board?",
        "A microcontroller pin cannot supply enough current",
        {"Motors can only run on AC power", "To measure how fast the motor spins", "To make the motor quieter"}
    },
    {
        2,
        "A 5 V supply is connected across a 250 ohm resistor. What current flows?",
        "20 mA",
        {"2 mA", "50 mA", "1.25 A"}
    },
    {
        2,
        "Which communication bus uses two wires called SDA and SCL?",
        "I2C",
        {"SPI", "UART", "CAN"}
    },
    {
        2,
        "What decides the angle of a hobby servo?",
        "The width of the control pulse",
        {"The supply voltage", "The number of pulses per minute", "The motor temperature"}
    },
    {
        2,
        "What does a 3D printing slicer produce that the printer actually reads?",
        "G-code",
        {"An STL file", "A JPEG preview", "A PDF of instructions"}
    },
    {
        2,
        "What does SLAM stand for in robotics?",
        "Simultaneous Localization and Mapping",
        {"Sensor Logic and Motion", "Simple Laser Automated Mapping", "Servo-Linked Arm Movement"}
    }
};

const std::vector<Question> hard = {
    {
        3,
        "Which motor type moves in fixed steps and can hold a position without a feedback sensor?",
        "Stepper motor",
        {"Brushed DC motor", "Hobby servo", "Brushless DC motor"}
    },
    {
        3,
        "What is ROS (Robot Operating System), really?",
        "A middleware framework for robot software",
        {"A real-time OS for microcontrollers", "A programming language for robots", "A robot physics simulator"}
    },
    {
        3,
        "In a PID controller, which term reacts to accumulated past error and removes steady-state error?",
        "Integral",
        {"Proportional", "Derivative", "Feedforward"}
    },
    {
        3,
        "Why do I2C lines need pull-up resistors?",
        "Devices only pull the line low, so resistors bring it back high",
        {"To increase the clock speed", "To protect devices from reverse polarity", "To isolate the bus from motor noise"}
    },
    {
        3,
        "What is a flyback diode across a motor for?",
        "Absorbs the voltage spike when the coil current is cut",
        {"Makes the motor spin faster", "Converts AC to DC", "Measures the motor current"}
    },
    {
        3,
        "A quadrature encoder has two channels, A and B. Besides speed, what do they tell you?",
        "The direction of rotation",
        {"The motor temperature", "The torque", "The battery level"}
    },
    {
        3,
        "In 3D printing, what is a 'Benchy'?",
        "A small boat model used to test printer quality",
        {"A type of filament", "A bed-leveling tool", "A slicer plugin"}
    }
};
