import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import javax.swing.Timer;

/**
 * This program is supposed to display a countdown, but a simple bug prevents
 * it from doing so.
 * 
 * @author Drue Coles
 */
public class Countdown1 {
    
    public static void main(String[] args) {
      
        class Counter implements ActionListener {

            private int count = 3;

            @Override
            public void actionPerformed(ActionEvent event) {
                if (count >= 0) {
                    System.out.printf("\tTimer: %d\n", count);
                }
                count--;
            }
        } 
            
        System.out.println("Main thread: starting.");  
        Timer t = new Timer(1000, new Counter());
		t.start();
    }  
}
