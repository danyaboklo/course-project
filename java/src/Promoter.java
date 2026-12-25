public class Promoter extends BaseDnaComponent implements Activatable {
    private boolean transcriptionEnabled;

    public Promoter(String name, String sequence) {
        super(name, sequence);

        this.transcriptionEnabled = false;

        System.out.println(
            "Создан промотор: " + name
        );
    }

    @Override
    public String getComponentType() {
        return "Промотор";
    }

    @Override
    public void activate() {
        enableTranscription();
    }

    @Override
    public void deactivate() {
        disableTranscription();
    }

    @Override
    public boolean isActive() {
        return transcriptionEnabled;
    }

    public void enableTranscription() {
        if (!validate()) {
            System.out.println(
                "Ошибка: невозможно активировать транскрипцию"
            );
            return;
        }

        transcriptionEnabled = true;

        System.out.println(
            "Транскрипция промотора " + getName() + " активирована"
        );
    }

    public void disableTranscription() {
        transcriptionEnabled = false;

        System.out.println(
            "Транскрипция промотора " + getName() + " деактивирована"
        );
    }

    @Override
    public String describe() {
        return header() + "\nПоследовательность ДНК: " + getDnaSequenceText() + "\n" +
            "Транскрипция: " +
            (transcriptionEnabled ? "активна" : "неактивна");
    }
}
