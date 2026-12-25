import java.util.function.Function;

public final class SummaryFormatter {
    private Function<ComponentSummary, String> policy;

    public SummaryFormatter(Function<ComponentSummary, String> policy) {
        setPolicy(policy);
    }

    public void setPolicy(Function<ComponentSummary, String> policy) {
        if (policy == null) {
            throw new GeneticRuleException("Форматирование не задано");
        }
        this.policy = policy;
    }

    public String format(ComponentSummary summary) {
        return policy.apply(summary);
    }
}
