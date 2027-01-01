import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import javax.swing.Timer;

/**
 * This program is supposed to display a countdown. The bug in the first 
 * version is no longer an issue, but the new approach introduces a more 
 * subtle problem..
 * 
 * @author Drue Coles
 */
public class Countdown2 {
    
    private static boolean done = false; 

    public static void main(String[] args) {
      
        class Counter implements ActionListener {

            private int count = 3;

            @Override
            public void actionPerformed(ActionEvent event) {
                System.out.printf("\tTimer: %d\n", count);
                if (count == 0) {
                    done = true;
                }
                count--;
            }
        } 
            
        System.out.println("Main thread: starting.");  
        Timer t = new Timer(1000, new Counter());
		    t.start();
        
        while (!done); // wait for the countdown to finish
       
        System.out.println("Main thread: goodbye.");
        System.exit(0);
    }  
}
