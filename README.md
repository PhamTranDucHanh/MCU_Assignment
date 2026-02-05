# Modifiable traffic light on custom scheduler

## Introduction
This project implements a modifiable traffic light system using a custom-built cooperative scheduler on the [NUCLEO-F103RB board](https://linhkiensmart.com/san-pham/kit-phat-trien-nucleo-f103rb-stm32f103rb/) (with STM32F103RB chip). The application features a set of push buttons that allow users to adjust and select different traffic light modes. All states and modes of the traffic light are managed using a finite state machine (FSM) design. The entire system is structured in an RTOS-like manner, where tasks are added and executed sequentially based on predefined timing, managed by the custom scheduler. This approach enables modular, flexible, and real-time control of the traffic light system for demonstration and educational purposes.

## Report & Demo video
Google Drive Links:
- Report: [Click here to view](https://drive.google.com/file/d/1nkN_o5iVBPGmFD1MI7ONXsSI41gtP0oc/view?usp=sharing)
- Demo video: [Click here to view](https://drive.google.com/file/d/1pjUrmj0n0z6_fxcYOMTapdNJYlXyBzjP/view?usp=sharing)

## Structure of Core Folder
```
Core/
├── Inc/
│   ├── buttons.h           # Button handling definitions
│   ├── common.h            # Common macros and typedefs
│   ├── display.h           # Display control definitions
│   ├── i2c-lcd.h           # I2C LCD interface definitions
│   ├── main.h              # Main program global declarations
│   ├── scheduler.h         # Scheduler function declarations
│   ├── software_timer.h    # Software timer declarations
│   ├── stm32f1xx_hal_conf.h
│   ├── stm32f1xx_it.h      
│   ├── tasks.h             # Task logic declarations
│   └── traffic_light.h     # Traffic light control declarations
├── Src/
│   ├── buttons.c           # Button handling implementation
│   ├── display.c           # Display control implementation
│   ├── i2c-lcd.c           # I2C LCD interface implementation
│   ├── main.c              # Main program entry point
│   ├── scheduler.c         # Scheduler logic implementation
│   ├── software_timer.c    # Software timer implementation
│   ├── stm32f1xx_hal_msp.c 
│   ├── stm32f1xx_it.c      
│   ├── syscalls.c          
│   ├── sysmem.c            
│   ├── system_stm32f1xx.c  
│   ├── tasks.c             # Task logic implementation
│   └── traffic_light.c     # Traffic light control implementation
└── Startup/
    └── startup_stm32f103rbtx.s # Startup assembly code for STM32F103RB
```

## My cooperative scheduler

This project uses a custom cooperative scheduler based on a delta-time linked list structure to manage and execute tasks. In this design, each task node stores the relative time (in ticks) until it should be executed, allowing efficient time management and minimal overhead for scheduling multiple tasks.

The four main interface functions of the scheduler are:

- **SCH_Init()**: Initializes the scheduler by resetting the task ID counter and setting up the main and run task lists. This function should be called at system startup to ensure the scheduler is in a clean state.

- **SCH_Add_Task()**: Adds a new task to the scheduler. The function takes a pointer to the task function, an initial delay, and a period (all in ticks). It inserts the task into the linked list in the correct time order, ensuring that tasks are executed at the right moment. Each task is assigned a unique ID for management.

- **SCH_Update()**: Called periodically (typically from a timer interrupt), this function decrements the prefix and the time of the head task in the list. When a task's countdown reaches zero, it becomes ready to run. This mechanism ensures precise timing for all scheduled tasks.

- **SCH_Dispatch_Tasks()**: Responsible for executing all tasks that are ready (time == 0). It moves these tasks to a run list, executes their functions, re-adds periodic tasks to the scheduler, and frees memory for one-time tasks. This function is typically called in the main loop.

This scheduler enables RTOS-like task management in a simple, resource-efficient way, making it ideal for embedded applications like this traffic light system. 

For more details and the full implementation of this scheduler, check out the GitHub repository below:[Click here to view](https://github.com/PhamTranDucHanh/MCU_LAB4_2310896)


## Traffic light finite state machine
<img width="1500" height="800" alt="image" src="https://github.com/user-attachments/assets/86e4efd5-6437-44c3-9846-4ef7a2803f05" />

The explanations for all the states and transitions of this system’s FSM are compiled in the report, which is referenced by the Google Drive link above.
