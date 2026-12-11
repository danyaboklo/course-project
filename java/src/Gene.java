
import java.util.Objects;

public class Gene extends BaseDnaComponent
{
    private boolean expressionActive;

    public Gene()
    {
        this("ArrayGene", "ATGC");
    }

    public Gene(String name, String sequence)
    {
        super(name, sequence);
        this.expressionActive = false;

        if (!validate())
        {
            System.out.println("Ошибка: некорректный ген");
        }
        else
        {
            System.out.println("Создан ген: " + name);
        }
    }

    // Глубокое копирование по умолчанию
    public Gene(Gene source)
    {
        this(source, true);
    }

    // Копирование с выбором типа
    public Gene(Gene source, boolean deepCopy)
    {
        super(source, deepCopy);

        this.expressionActive = source.expressionActive;

        System.out.println(
            "Создана копия гена: " + name
        );
    }

    @Override
    public String getComponentType()
    {
        return "Ген";
    }

    public void activateExpression()
    {
        if (!validate())
        {
            System.out.println(
                "Ошибка: экспрессия некорректного гена невозможна"
            );
            return;
        }

        expressionActive = true;

        System.out.println(
            "Экспрессия гена " + name + " активирована"
        );
    }

    public void deactivateExpression()
    {
        expressionActive = false;

        System.out.println(
            "Экспрессия гена " + name + " деактивирована"
        );
    }

    // Демонстрация this и возврата текущего объекта
    public Gene setExpressionActive(boolean active)
    {
        if (active && !validate())
        {
            throw new IllegalStateException(
                "Нельзя активировать некорректный ген"
            );
        }

        this.expressionActive = active;

        return this;
    }

    @Override
    public String describe()
    {
        return super.describe() + "\n" +
            "Экспрессия: " +
            (expressionActive ? "активна" : "неактивна");
    }

    // Структурное сравнение генов по имени и последовательности ДНК.
    @Override
    public boolean equals(Object object)
    {
        if (this == object)
        {
            return true;
        }

        if (object == null || getClass() != object.getClass())
        {
            return false;
        }

        Gene other = (Gene) object;

        return Objects.equals(name, other.name) &&
            Objects.equals(
                dnaSequence.getSequence(),
                other.dnaSequence.getSequence()
            );
    }

    @Override
    public int hashCode()
    {
        return Objects.hash(
        getClass(),
        name,
        dnaSequence.getSequence()
        );
    }
}
