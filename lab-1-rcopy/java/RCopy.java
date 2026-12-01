import java.io.*;

public class RCopy
{
    static final int BUFFER_SIZE = 4000; // chunk size
    
    // flips the first n bytes of buf
    static void reverse(byte[] buf, int n) {
        for (int left = 0, right = n - 1; left < right; left++, right--) {
            byte tmp = buf[left];
            buf[left] = buf[right];
            buf[right] = tmp;
        }
    }
    
    public static void main(String[] argv) {
         // need exactly two args source & destination
        if (argv.length != 2) {
            System.err.println("Usage: java RCopy <source_file> <destination_file>");
            System.exit(1);
        }

        // files get closed when try block ends
        try (RandomAccessFile sourceFile = new RandomAccessFile(argv[0], "r");
             FileOutputStream destinationFile = new FileOutputStream(argv[1])) {

            long remainingBytes = sourceFile.length(); // size of source file
            byte[] buffer = new byte[BUFFER_SIZE];

            // going through file from end to start
            while (remainingBytes > 0) {
                // full chunk whatever is left at the start
                int bytesToRead = (int) Math.min(remainingBytes, BUFFER_SIZE);

                // jump to chunk and read it
                sourceFile.seek(remainingBytes - bytesToRead);
                sourceFile.readFully(buffer, 0, bytesToRead);

                // flip the chunk
                reverse(buffer,bytesToRead);

                // write it out and move on
                destinationFile.write(buffer, 0, bytesToRead);
                remainingBytes -= bytesToRead;
            }

        } catch (IOException e) {
            // missing file read/write error etc.
            System.err.println("Error: " + e.getMessage());
            System.exit(1);
        }


    }
}