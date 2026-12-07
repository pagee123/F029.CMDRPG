enum class JobType {
    Warrior = 1,
    Mage = 2
};

struct JobStats {
    std::string jobName;
    int hp;
    int mp;
    int attack;
    int defense;
};

class JobConfig {
public:
    static const JobStats& getStats(JobType job) {
        static const std::unordered_map<JobType, JobStats> statsTable = {
            { JobType::Warrior, { "戰士", 140, 40, 18, 12 } },
            { JobType::Mage,    { "法師", 80, 150, 25, 5 } }
        };

        auto it = statsTable.find(job);
        if (it != statsTable.end()) {
            return it->second;
        }
        return statsTable.at(JobType::Warrior);
    }
};