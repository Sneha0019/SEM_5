import java.io.*;
import java.net.*;

public class Client1 {
    private Socket socket = null;
    private DataInputStream input = null;
    private DataOutputStream out = null;

    // Constructor to specify IP address and port
    public Client1(String address, int port) {
        try {
            // Establish a connection
            socket = new Socket(address, port);
            System.out.println("Connected");

            // Takes input from terminal
            input = new DataInputStream(System.in);

            // Sends output to the socket
            out = new DataOutputStream(socket.getOutputStream());
        } catch (UnknownHostException u) {
            System.out.println("Unknown host: " + u.getMessage());
            return;
        } catch (IOException i) {
            System.out.println("IO error: " + i.getMessage());
            return;
        }

        // String to read message from input
        String line = "";

        // Keep reading until "BYE" is input
        while (!line.equals("BYE")) {
            try {
                line = input.readLine();
                out.writeUTF(line);
            } catch (IOException i) {
                System.out.println("IO error: " + i.getMessage());
            }
        }

        // Close the connection
        try {
            input.close();
            out.close();
            socket.close();
        } catch (IOException i) {
            System.out.println("IO error: " + i.getMessage());
        }
    }

    public static void main(String[] args) {
        new Client1("127.0.0.1", 5005);
    }
}
