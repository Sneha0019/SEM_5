import java.io.*;
import java.net.*;

class MyServer1 {
    public static void main(String[] args) {
        try (ServerSocket serverSocket = new ServerSocket(3333)) {
            System.out.println("Server is listening on port 3333");

            // Accept client connection
            try (Socket clientSocket = serverSocket.accept();
                 DataInputStream din = new DataInputStream(clientSocket.getInputStream());
                 DataOutputStream dout = new DataOutputStream(clientSocket.getOutputStream());
                 BufferedReader br = new BufferedReader(new InputStreamReader(System.in))) {

                System.out.println("Client connected");

                String clientMessage = "", serverResponse = "";

                // Communication loop
                while (!clientMessage.equalsIgnoreCase("BYE")) {
                    clientMessage = din.readUTF(); // Receive message from client
                    System.out.println("Client says: " + clientMessage);

                    if (!clientMessage.equalsIgnoreCase("BYE")) {
                        System.out.print("Enter response for client: ");
                        serverResponse = br.readLine(); // Read response from server operator
                        dout.writeUTF(serverResponse); // Send response to client
                        dout.flush();
                    }
                }
            } catch (IOException e) {
                System.err.println("Error in server-client communication: " + e.getMessage());
            }
        } catch (IOException e) {
            System.err.println("Server failed to start: " + e.getMessage());
        }
    }
}
