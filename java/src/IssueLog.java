import java.io.BufferedWriter;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.charset.StandardCharsets;

public class IssueLog implements AutoCloseable {
    private final String title;
    private final BufferedWriter writer;
    private boolean closed;

    public IssueLog(String title) throws IOException {
        this.title = title;
        Path path = Path.of("out", "simulation.log");
        Files.createDirectories(path.getParent());
        writer = Files.newBufferedWriter(path, StandardCharsets.UTF_8);
        System.out.println("[+] Журнал открыт: " + title);
    }

    public void write(String line) throws IOException {
        if (closed) {
            throw new IllegalStateException("Журнал уже закрыт");
        }

        writer.write(line);
        writer.newLine();
        System.out.println("    " + line);
    }

    @Override
    public void close() throws IOException {
        if (!closed) {
            writer.close();
            closed = true;
            System.out.println("[-] Журнал закрыт: " + title);
        }
    }
}
