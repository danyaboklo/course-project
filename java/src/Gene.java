import java.util.Objects;

public class Gene extends BaseDnaComponent implements Activatable, Comparable<Gene> {
    private boolean expressionActive;

    public Gene() {
        this("ArrayGene", "ATGC");
    }

    public Gene(String name, String sequence) {
        super(name, sequence);
        this.expressionActive = false;

        if (name == null || name.isEmpty() || !DnaSequence.isValidSequence(sequence)) {
            System.out.println("Ошибка: некорректный ген");
        } else {
            System.out.println("Создан ген: " + name);
        }
    }

    // Глубокое копирование по умолчанию
    public Gene(Gene source) {
        this(source, true);
    }

    // Копирование с выбором типа
    public Gene(Gene source, boolean deepCopy) {
        super(source, deepCopy);

        this.expressionActive = source.expressionActive;

        System.out.println(
            "Создана копия гена: " + source.getName()
        );
    }

    public static String getKind() {
        return "Ген";
    }

    @Override
    public String getComponentType() {
        return "Ген";
    }

    @Override
    public void activate() {
        activateExpression();
    }

    @Override
    public void deactivate() {
        deactivateExpression();
    }

    @Override
    public boolean isActive() {
        return isExpressionActive();
    }

    public void activateExpression() {
        if (!validate()) {
            System.out.println(
                "Ошибка: экспрессия некорректного гена невозможна"
            );
            return;
        }

        expressionActive = true;

        System.out.println(
            "Экспрессия гена " + getName() + " активирована"
        );
    }

    public void deactivateExpression() {
        expressionActive = false;

        System.out.println(
            "Экспрессия гена " + getName() + " деактивирована"
        );
    }

    // Демонстрация this и возврата текущего объекта
    public Gene setExpressionActive(boolean active) {
        if (active && !validate()) {
            throw new IllegalStateException(
                "Нельзя активировать некорректный ген"
            );
        }

        this.expressionActive = active;

        return this;
    }

    public boolean isExpressionActive() {
        return expressionActive;
    }

    @Override
    public String describe() {
        return super.describe() + "\n" +
            "Экспрессия: " +
            (expressionActive ? "активна" : "неактивна");
    }

    // Структурное сравнение генов по имени и последовательности ДНК.
    @Override
    public boolean equals(Object object) {
        if (this == object) {
            return true;
        }

        if (object == null || getClass() != object.getClass()) {
            return false;
        }

        Gene other = (Gene) object;

        return Objects.equals(getName(), other.getName()) &&
            Objects.equals(
                getDnaSequenceText(),
                other.getDnaSequenceText()
            );
    }

    @Override
    public int compareTo(Gene other) {
        int byName = getName().compareTo(other.getName());
        if (byName != 0) {
            return byName;
        }
        int bySequence = getDnaSequenceText().compareTo(other.getDnaSequenceText());
        if (bySequence != 0) {
            return bySequence;
        }
        return getClass().getName().compareTo(other.getClass().getName());
    }

    @Override
    public int hashCode() {
        return Objects.hash(
            getClass(),
            getName(),
            getDnaSequenceText()
        );
    }
}
