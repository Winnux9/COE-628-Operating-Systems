/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package coe628.lab9;

/**
 *
 * @author Winnux Ocampo
 */
public class DiningPhilosophers {
    private static final int NUM_PHILOSOPHERS = 4;
    private static final Semaphore[] forks = new Semaphore[NUM_PHILOSOPHERS];
    private static int philosophersCompleted = 0;

    public static void main(String[] args) {
        for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
            forks[i] = new Semaphore(1);
            new Thread(new Philosopher(i)).start();
        }
    }

    static class Philosopher extends Thread {
        private final int id;
        private final int leftFork;
        private final int rightFork;

        public Philosopher(int id) {
            this.id = id;
            this.leftFork = id;
            this.rightFork = (id + 1) % NUM_PHILOSOPHERS;
        }

        @Override
        public void run() {
            try {
                while (true) {
                    //Method for philosophers to think
                    //(Thinking is random so output changes every run)
                    long randomNum = (long) (Math.random() * 100);
                    Thread.sleep(randomNum);
                    
                    //Method for philosophers to pick up forks 
                    //(Last philosopher tries to pickup right fork first then left fork)
                    if (id == NUM_PHILOSOPHERS - 1) {
                        forks[rightFork].down();
                        System.out.println("Fork " + (rightFork + 1) + " taken by Philosopher " + (id + 1));
                        forks[leftFork].down();
                        System.out.println("Fork " + (leftFork + 1) + " taken by Philosopher " + (id + 1));
                    } else {
                        forks[leftFork].down();
                        System.out.println("Fork " + (leftFork + 1) + " taken by Philosopher " + (id + 1));
                        forks[rightFork].down();
                        System.out.println("Fork " + (rightFork + 1) + " taken by Philosopher " + (id + 1));
                    }
                    
                    //Method for philosophers to eat using the forks
                    Thread.sleep(randomNum);
                    synchronized (DiningPhilosophers.class) {
                        philosophersCompleted++;
                        System.out.println("Philosopher " + (id + 1) + " completed his dinner.");
                        System.out.println("Till now num of philosophers completed dinner are " + philosophersCompleted);
                    }
                    
                    //Method for philosophers to put down forks
                    forks[leftFork].up();
                    forks[rightFork].up();
                    System.out.println("Philosopher " + (id + 1) + " released fork " + (leftFork + 1) + " and fork "+ (rightFork + 1));
                    
                    break; // End statment
                }
                        
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
    }
}
