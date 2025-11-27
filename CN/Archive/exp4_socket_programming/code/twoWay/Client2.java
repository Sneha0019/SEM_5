import java.io.*;
import java.net.*;

class MyClient1 {
    public static void main(String[] args) {
        try (Socket socket = new Socket("localhost", 3333); 
             DataInputStream din = new DataInputStream(socket.getInputStream());
             DataOutputStream dout = new DataOutputStream(socket.getOutputStream());
             BufferedReader br = new BufferedReader(new InputStreamReader(System.in))) {

            String userInput = "", serverResponse = "";

            // Communication loop
            while (!userInput.equalsIgnoreCase("BYE")) {
                System.out.print("Enter message for server: ");
                userInput = br.readLine(); // Read user input
                dout.writeUTF(userInput); // Send to server
                dout.flush();

                if (!userInput.equalsIgnoreCase("BYE")) {
                    serverResponse = din.readUTF(); // Read response from server
                    System.out.println("Server says: " + serverResponse);
                }
            }
        } catch (IOException e) {
            System.err.println("Error in client communication: " + e.getMessage());
        }
    }
}
