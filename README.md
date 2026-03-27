# Tap_of_Fate-Game
A multithreaded reflex-based game in C that simulates real-time signal changes and user interaction using POSIX threads and semaphores.

Features:

1. Multithreading with POSIX threads
2. Thread synchronization using semaphores
3. Real-time Red/Green signal switching
4. Interactive user input with score tracking
5. Game-over condition on wrong action

How It Works:

A thread randomly toggles between Red and Green signals.
Another thread displays the current signal.
User presses a key to respond: correct on Green, game over on Red.

Technologies:

1. C Programming
2. POSIX Threads (pthread)
3. Semaphores (semaphore.h)
4. Standard C Libraries
