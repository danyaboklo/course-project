public abstract class BaseDnaComponent {
    private final String name;
    private final DnaSequence dnaSequence;

    private static int createdCount = 0;

    protected BaseDnaComponent(String name, String sequence) {
        if (name == null || name.isEmpty()) {
            throw new GeneticRuleException("Имя компонента не может быть пустым");
        }
        this.name = name;
        this.dnaSequence = new DnaSequence(sequence);

        createdCount++;

        System.out.println(
            "Создан компонент ДНК: " + name
        );
    }

    // Конструктор копирования
    protected BaseDnaComponent(
        BaseDnaComponent source,
        boolean deepCopy
    ) {
        if (source == null) {
            throw new IllegalArgumentException(
                "Источник копирования не может быть null"
            );
        }

        this.name = source.name;

        if (deepCopy) {
            this.dnaSequence = new DnaSequence(
                source.dnaSequence
            );
        } else {
            this.dnaSequence = source.dnaSequence;
        }

        createdCount++;
        System.out.println((deepCopy ? "Глубоко скопирован компонент ДНК: " :
                "Поверхностно скопирован компонент ДНК: ") + name);
    }

    public static String getKind() {
        return "Компонент ДНК";
    }

    public abstract String getComponentType();

    public final boolean validate() {
        return name != null &&
               !name.isEmpty() &&
               dnaSequence.validate();
    }

    public final String getName() {
        return name;
    }

    public String getDnaSequenceText() {
        return dnaSequence.getSequence();
    }

    public void updateDnaSequence(String sequence) {
        dnaSequence.setSequence(sequence);
    }

    // Общая часть описания доступна наследникам, но не внешним клиентам.
    protected final String header() {
        return "Компонент ДНК (" + getComponentType() + "): " + name;
    }

    public String describe() {
        return header() + "\n" + dnaSequence.toString();
    }

    public void printInfo() {
        System.out.println(describe());
    }

    public void sendTo(GeneticConstruction construction) {
        construction.reportComponent(this);
    }

    public static int getCreatedCount() {
        return createdCount;
    }

    @Override
    public String toString() {
        return describe();
    }
}
