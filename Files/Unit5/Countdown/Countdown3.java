import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import javax.swing.Timer;

/**
 * Displays a countdown. This is the right way to do it. 
 * 
 * @author Drue Coles
 */
public class Countdown3 {
    
    private static Timer t; 

    public static void main(String[] args) {
      
        class Counter implements ActionListener {

            private int count = 3;

            @Override
            public void actionPerformed(ActionEvent event) {
                System.out.printf("\tTimer: %d\n", count);
                if (count == 0) {
                    t.stop();
                }
                count--;
            }
        } 

        System.out.println("Main thread: starting.");  
        t = new Timer(1000, new Counter());
        t.start();
       
        while (t.isRunning()); // wait for the countdown to finish
        
        System.out.println("Main thread: goodbye.");
        System.exit(0);
    }  
}
