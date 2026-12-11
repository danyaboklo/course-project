
public final class Terminator extends BaseDnaComponent
{
    private boolean transcriptionTerminated;

    public Terminator(String name, String sequence)
    {
        super(name, sequence);

        this.transcriptionTerminated = false;

        System.out.println(
            "Создан терминатор: " + name
        );
    }

    @Override
    public String getComponentType()
    {
        return "Терминатор";
    }

    public void terminateTranscription()
    {
        if (!validate())
        {
            System.out.println(
                "Ошибка: невозможно завершить транскрипцию"
            );
            return;
        }

        transcriptionTerminated = true;

        System.out.println(
            "Транскрипция завершена терминатором " + name
        );
    }

    @Override
    public String describe()
    {
        return super.describe() + "\n" +
               "Завершение транскрипции: " +
               (transcriptionTerminated ? "выполнено" : "не выполнено");
    }
}
