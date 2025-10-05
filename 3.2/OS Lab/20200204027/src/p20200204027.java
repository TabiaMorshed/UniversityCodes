import java.util.*;
class processpriority extends Process{
    int priority, originalCpuBurstTime;
    processpriority(int processNumber, int arrivalTime, int cpuBurstTime, int priority) {
        super(processNumber, arrivalTime, cpuBurstTime);
        this.priority=priority;
        this.originalCpuBurstTime = cpuBurstTime;
    }
}


public class p20200204027{
    private static final char START_CHAR = 'A';

    public static void main(String[] args) {
        Scanner inputScanner = new Scanner(System.in);
        System.out.print("Enter the number of processes: ");
        int numberOfProcesses = inputScanner.nextInt();

        processpriority[] processes = new processpriority[numberOfProcesses];
        System.out.println("Enter the CPU times:");

        for (int i = 0; i < numberOfProcesses; i++) {
            int cpuBurstTime = inputScanner.nextInt();
            processes[i] = new processpriority(i + 1, 0, cpuBurstTime, 0);
        }

        System.out.println("Enter the arrival times:");

        for (int i = 0; i < numberOfProcesses; i++) {
            int arrivalTime = inputScanner.nextInt();
            processes[i].arrivalTime = arrivalTime;
        }

        System.out.println("Enter the priority values:");

        for (int i = 0; i < numberOfProcesses; i++) {
            int priority = inputScanner.nextInt();
            processes[i].priority = priority;
        }


        Arrays.sort(processes, Comparator.comparingInt(p -> p.arrivalTime));


        preemptivePriorityScheduling(Arrays.copyOf(processes, processes.length));
    }


    private static void preemptivePriorityScheduling(processpriority[] processes) {
        List<processpriority> completedProcesses = new ArrayList<>();
        PriorityQueue<processpriority> queue = new PriorityQueue<>(Comparator.comparingInt(p -> p.priority));

        int currentTime = 0;
        int index = 0;

        System.out.println("\nPreemptive Gantt Chart:");
        System.out.print(currentTime);

        while (index < processes.length || !queue.isEmpty()) {
            while (index < processes.length && processes[index].arrivalTime <= currentTime) {
                processes[index].originalCpuBurstTime = processes[index].cpuBurstTime;
                queue.add(processes[index]);
                index++;
            }

            if (!queue.isEmpty()) {
                processpriority currentProcess = queue.poll();
                int burstTime = currentProcess.cpuBurstTime;
                if (index < processes.length) {
                    burstTime = Math.min(burstTime, processes[index].arrivalTime - currentTime);
                }

                currentTime += burstTime;
                currentProcess.cpuBurstTime -= burstTime;

                for (int j = 0; j < burstTime; j++) {
                    System.out.print("--" + (char) ('A' + currentProcess.processNumber) + "--");
                }

                if (currentProcess.cpuBurstTime > 0) {
                    queue.add(currentProcess);
                } else {
                    currentProcess.completionTime = currentTime;
                    currentProcess.turnaroundTime = currentProcess.completionTime - currentProcess.arrivalTime;
                    currentProcess.waitingTime = currentProcess.turnaroundTime - currentProcess.originalCpuBurstTime;
                    completedProcesses.add(currentProcess);
                }
                System.out.print(currentTime);
            } else if (index < processes.length) {
                currentTime = processes[index].arrivalTime;
            }
        }

        System.out.println();
        printResults(completedProcesses, "Preemptive");
    }

    private static void printResults(List<processpriority> processes, String type) {

        System.out.println(type + " Priority Scheduling:");
        int totalWaitingTime = 0;
        int totalTurnaroundTime = 0;

        for (processpriority process : processes) {
            totalWaitingTime += process.waitingTime;
            totalTurnaroundTime += process.turnaroundTime;
            System.out.printf(
                    "\nProcess %c - Arrival Time: %d, CPU Burst Time: %d, Waiting Time: %d, Turnaround Time: %d",
                    START_CHAR + process.processNumber, process.arrivalTime, process.originalCpuBurstTime,
                    process.waitingTime, process.turnaroundTime);
        }

        double averageWaitingTime = (double) totalWaitingTime / processes.size();
        double averageTurnaroundTime = (double) totalTurnaroundTime / processes.size();


        System.out.println("\nAverage Waiting Time: " + averageWaitingTime);
        System.out.println("\nAverage Turnaround Time: " + averageTurnaroundTime);
    }
}
