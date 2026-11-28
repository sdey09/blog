## Java Threads

Threads are fundamental units of execution in Java that allows programs to perform multiple tasks concurrently.
### Processes vs Threads

One Process can have multiple Threads.

#### Process
- An independent program with its own memory space
- Creating a new process is resource intensive
- A process crashes are isolated and don't necessarily affect other processes

#### Threads
- A lightweight unit of execution within a process
- Shared memory within the same process
- Shares resources with other threads in the same process
- A thread crash can potentially bring down the entire process and all its thread

***Example***
- Chrome runs each table in separate process


## Key features of Threads
- Concurrent Execution
- Resource Sharing
- LightWeight


### Creating Threads in Java

1. Extending the `Thread` Class

```java
class MyThread extends Thread{
	@Override
	public void run(){
		
	}
}

MyThread t1 = new MyThread();
MyThread t2 = new MyThread();

t1.start();
t2.start();

```

2. Implementing the `Runnable` Interface

```java

class MyRunnable implements Runnable {
	@Override
	public void run(){}
}

MyRunnable runnable = new MyRunnable();
Thread t1 = new Thread(runnable);
Thread t2 = new Thread(runnable);

t1.start();
t2.start();

```

Why prefer `Runnable` vs `Thread`????

3. Using `Callable` interface
	`Callable` return results and throw checked exceptions, while `Runnable` cannot throw.
	- Checked Exceptions are checked a compiled-time
	- Unchecked Exceptions are runtime errors

```java

public class CallableExample {
    public static void main(String[] args) throws Exception {
        ExecutorService executor = Executors.newSingleThreadExecutor();

        // Callable that computes a sum and returns it
        Callable<Integer> task = () -> {
            int sum = 0;
            for (int i = 1; i <= 10; i++) {
                sum += i;
            }
            return sum;
        };

        Future<Integer> future = executor.submit(task);
        System.out.println("Sum = " + future.get());
        executor.shutdown();
    }
}
```

![[Screenshot 2026-11-09 at 1.23.12 PM.png]]


##### What is the difference between `start` and `run` methods?
	The `start` method begins thread execution and calls the `run()` method
	while `run()` method simply contains the code to be executed.
	Directly calling run won't create a new thread.

##### What is the difference between `sleep()` and `wait()`?
- `sleep()` causes the current thread to pause for a specified time without releasing locks
- `wait()` causes the current thread to wait until another thread invoke `notify()` or `notifiyAll()`
- `wait()` pauses until another thread calls `notify()`/`notifyAll()` on the same object. It **releases** the lock while waiting.
- `wait()` and `notify()` must be called inside a `synchronized` block on the same object, or you’ll get an `IllegalMonitorStateException`.

`synchronized` means the method is locked and only one thread can access the method


```java

public class SleepNotifyEasy {

    public static void main(String[] args) throws InterruptedException {
        Object lock = new Object();

        Waiter waiter = new Waiter(lock);
        Notifier notifier = new Notifier(lock);

        waiter.start();
        Thread.sleep(500);   // let the waiter start first
        notifier.start();
    }
}

class Waiter extends Thread {
    private Object lock;

    Waiter(Object lock) {
        this.lock = lock;
    }

    public void run() {
        synchronized (lock) {
            try {
                System.out.println("Waiter: waiting...");
                lock.wait();   // sleeps until notified
                System.out.println("Waiter: got notified!");
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
    }
}

class Notifier extends Thread {
    private Object lock;

    Notifier(Object lock) {
        this.lock = lock;
    }

    public void run() {
        try {
            System.out.println("Notifier: sleeping 2 seconds...");
            Thread.sleep(2000);
        } catch (InterruptedException e) {
            e.printStackTrace();
        }

        synchronized (lock) {
            System.out.println("Notifier: calling notify");
            lock.notify();   // wakes the waiter
        }
    }
}

```

```java

class SharedResource {
    public synchronized void waitExample() {
        try {
            System.out.println(Thread.currentThread().getName() + ": waiting...");
            wait();
            System.out.println(Thread.currentThread().getName() + ": resumed!");
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
    }

    public synchronized void notifyOne() {
        System.out.println(Thread.currentThread().getName() + ": calling notify...");
        notify();
    }
}

class WaitTask implements Runnable {
    private SharedResource shared;

    WaitTask(SharedResource shared) {
        this.shared = shared;
    }

    public void run() {
        shared.waitExample();      // uses the shared object
    }
}

class NotifyTask implements Runnable {
    private SharedResource shared;

    NotifyTask(SharedResource shared) {
        this.shared = shared;
    }

    public void run() {
        try {
            Thread.sleep(2000);    // give the waiter time to start waiting
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
        shared.notifyOne();        // same shared object
    }
}

public class MainClass {
    public static void main(String[] args) {
        SharedResource shared = new SharedResource();   // <-- the line you asked about

        Thread t1 = new Thread(new WaitTask(shared), "Thread-1");
        Thread notifier = new Thread(new NotifyTask(shared), "Notifier");

        t1.start();
        notifier.start();
    }
}

```