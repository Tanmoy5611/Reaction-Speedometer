package infrastructure2.project.reactionspeedstat;

import com.fazecast.jSerialComm.SerialPort;
import javafx.application.Application;
import javafx.application.Platform;
import javafx.scene.Scene;
import javafx.scene.chart.*;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.layout.VBox;
import javafx.stage.Stage;

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class ReactionLiveChartApp extends Application {

    private final String portName = "/dev/tty.usbmodem111101";                       // ⚠️ Change if needed
    private final XYChart.Series<String, Number> series = new XYChart.Series<>();         // hold the data series for the bar chart
    private final Label statusLabel = new Label("⏳ Waiting for level averages...");

    @Override
    public void start(Stage stage) {
        stage.setTitle("📊 Reaction Speedometer Stats");

        // Set up the X and Y axes for the bar chart
        CategoryAxis xAxis = new CategoryAxis();   // X-axis will show levels
        NumberAxis yAxis = new NumberAxis();       // Y-axis will show time values
        xAxis.setLabel("Level");
        yAxis.setLabel("Avg Reaction Time (ms)");

        BarChart<String, Number> barChart = new BarChart<>(xAxis, yAxis);
        barChart.setTitle("Level-wise Reaction Times");
        barChart.getData().add(series);                    // Add data to chart
        barChart.setLegendVisible(false);

        Button reloadButton = new Button("🔄 Reload Stats");   // Create a button to reload stats from Arduino
        // When clicked, start a new thread to read data from Arduino
        reloadButton.setOnAction(e -> new Thread(this::readFromArduino).start());

        // Arrange all UI components vertically with spacing of 10
        VBox root = new VBox(10, statusLabel, barChart, reloadButton);
        root.setStyle("-fx-padding: 20; -fx-alignment: center; -fx-background-color: #ffffff;");
        // Set padding, center alignment, and white background

        stage.setScene(new Scene(root, 800, 500));
        stage.show();

        // Auto-start on launch
        new Thread(this::readFromArduino).start();
    }

    // Method to read level-wise reaction time stats from Arduino serial port
    private void readFromArduino() {
        Platform.runLater(() -> {
            statusLabel.setText("📡 Reading from Arduino...");
            series.getData().clear();
        });

        SerialPort port = SerialPort.getCommPort(portName);   // Get the serial port using the portName defined earlier
        port.setBaudRate(9600);                              // Communication speed = 9600 bps

        // Try to open the serial port, else show error and return
        if (!port.openPort()) {
            Platform.runLater(() -> statusLabel.setText("❌ Port open failed."));
            return;
        }

        // Try-with-resources to read data line by line from Arduino
        try (BufferedReader reader = new BufferedReader(new InputStreamReader(port.getInputStream()))) {
            String line;                         // Holds each line of serial input
            boolean started = false;              // Will turn true when "BEGIN_STATS" found
            Pattern levelPattern = Pattern.compile("Level (\\d+) avg: (\\d+) ms");

            long timeout = System.currentTimeMillis() + 15000;

            // Keep reading lines until timeout
            while (System.currentTimeMillis() < timeout && (line = reader.readLine()) != null) {
                System.out.println("📥 " + line);

                // Arduino signals when actual data starts
                if (line.contains("BEGIN_STATS")) {
                    started = true;
                    Platform.runLater(() -> series.getData().clear());
                    // when END_STATS is received, stop reading, update status
                } else if (line.contains("END_STATS")) {
                    Platform.runLater(() -> statusLabel.setText("✅ Stats updated successfully!"));
                    break;
                    // While reading actual stats
                } else if (started) {
                    Matcher m = levelPattern.matcher(line);
                    if (m.matches()) {
                        final String level = "Level " + m.group(1);
                        final int value = Integer.parseInt(m.group(2));

                        // 🎨 Assign color per level
                        String[] colors = { "#e6194b", "#3cb44b", "#ffe119", "#4363d8", "#f58231", "#911eb4" };
                        int index = Integer.parseInt(m.group(1)) - 1;
                        String color = colors[index % colors.length];

                        // While reading actual stats
                        Platform.runLater(() -> {
                            XYChart.Data<String, Number> data = new XYChart.Data<>(level, value);
                            data.nodeProperty().addListener((obs, oldNode, newNode) -> {
                                if (newNode != null) {
                                    newNode.setStyle("-fx-bar-fill: " + color + ";");
                                }
                            });
                            series.getData().add(data);
                        });
                    }
                }
            }
        } catch (Exception e) {
            // In case reading from the serial port fails
            Platform.runLater(() -> statusLabel.setText("❌ Error: " + e.getMessage()));
        } finally {
            port.closePort();
        }
    }

    public static void main(String[] args) {
        launch(args);
    }
}