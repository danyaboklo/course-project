
public abstract class BaseDnaComponent
{
    protected final String name;
    protected final DnaSequence dnaSequence;

    private static int createdCount = 0;

    protected BaseDnaComponent(String name, String sequence)
    {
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
    )
    {
        if (source == null)
        {
            throw new IllegalArgumentException(
                "Источник копирования не может быть null"
            );
        }

        this.name = source.name;

        if (deepCopy)
        {
            this.dnaSequence = new DnaSequence(
                source.dnaSequence
            );
        }
        else
        {
            this.dnaSequence = source.dnaSequence;
        }

        createdCount++;

        System.out.println(
            "Создан компонент ДНК: " + name
        );
    }

    public abstract String getComponentType();

    public boolean validate()
    {
        return name != null &&
               !name.isEmpty() &&
               dnaSequence.validate();
    }

    public final String getName()
    {
        return name;
    }

    public String getDnaSequenceText()
    {
        return dnaSequence.getSequence();
    }

    public void updateDnaSequence(String sequence)
    {
        dnaSequence.setSequence(sequence);
    }

    public String describe()
    {
        return "Компонент ДНК (" + getComponentType() + "): "
               + name + "\n"
               + dnaSequence.toString();
    }

    public void printInfo()
    {
        System.out.println(describe());
    }

    public static int getCreatedCount()
    {
        return createdCount;
    }

    @Override
    public String toString()
    {
        return describe();
    }
}
