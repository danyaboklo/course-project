public class Promoter extends BaseDnaComponent {
    private boolean transcriptionEnabled;

    public Promoter(String name, String sequence) {
        super(name, sequence);

        this.transcriptionEnabled = false;

        System.out.println(
            "Создан промотор: " + getName()
        );
    }

    @Override
    public String getComponentType() {
        return "Промотор";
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
