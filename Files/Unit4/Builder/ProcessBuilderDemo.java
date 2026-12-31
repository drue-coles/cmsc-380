import java.util.Scanner;
import java.io.IOException;

/**
 * Demonstrates the use of the Process and ProcessBuilder classes to run a process outside the JVM.
 *
 * @author Drue Coles
 */
public class ProcessBuilderDemo {

    public static void main(String[] args) throws IOException {

        Scanner waitForUserInput = new Scanner(System.in);

        System.out.print("\nHit ENTER to run ls outside the JVM. ");
        waitForUserInput.nextLine();
        System.out.println();
        run("ls");

        System.out.print("Hit ENTER to run cat outside the JVM. ");
        waitForUserInput.nextLine();
        System.out.println();
        run("cat", "squares.c");

        System.out.print("Hit ENTER to compile and run a C program. ");
        waitForUserInput.nextLine();
        waitForUserInput.close();

        // Compile and run the C program.
        System.out.println("\nCompiling...");
        run("gcc", "squares.c");
        System.out.println("Running...\n");
        run("./a.out", "a.out");
    }

    /**
     * Creates and runs a process specified by one or two arguments.
     */
    private static void run(String ... args) throws IOException {
        ProcessBuilder builder;
        if (args.length == 1) {
            builder = new ProcessBuilder(args[0]);
        } else {
            builder = new ProcessBuilder(args[0], args[1]);
        }

        Process process = builder.start();
        Scanner in = new Scanner(process.getInputStream());
        while (in.hasNext()) {
            System.out.println(in.nextLine());
        }
        in.close();
        System.out.println();
    }
}
