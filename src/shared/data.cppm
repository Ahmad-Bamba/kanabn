export module kanabn.data;

import std;

export namespace kanabn {

enum class StageCode : std::size_t {
    Backlog = 0,
    Done = 1,
    // any other int is valid. 0 and 1 are just reserved.
};

class ISerializable {
public:
    virtual ~ISerializable() = default;

    virtual auto Serialize() const -> std::vector<std::byte> = 0;
    virtual auto Deserialize(const std::vector<std::byte>&) -> void = 0; 
};

struct Task : public ISerializable {
private:
    std::size_t m_task_code;
public:
    std::string m_title;
    std::string m_description;
    std::size_t m_project_code{};
    StageCode m_stage_code{};

    explicit Task(std::size_t task_code) : m_task_code(task_code) {}

    auto GetTaskCode() const -> std::size_t;

    // ISerializable
    auto Serialize() const -> std::vector<std::byte>;
    auto Deserialize(const std::vector<std::byte>&) -> void;
};

struct Project : public ISerializable {
private:
    std::size_t m_project_code;
public:
    std::string m_project_title;
    std::string m_project_abbreviation;
    std::string m_project_description;

    explicit Project(std::size_t project_code) : m_project_code(project_code) {}

    auto GetProjectCode() const -> std::size_t;

    // ISerializable
    auto Serialize() const -> std::vector<std::byte>;
    auto Deserialize(const std::vector<std::byte>&) -> void; 
};

struct Stage : public ISerializable {
private:
    StageCode m_stage_code;
public:
    std::string m_stage_name;
    
    explicit Stage(std::size_t stage_code) 
        : m_stage_code(StageCode{stage_code}) {}
    
    auto GetStageCode() const -> StageCode;

    // ISerializable
    auto Serialize() const -> std::vector<std::byte>;
    auto Deserialize(const std::vector<std::byte>&) -> void; 
};

struct Board : public ISerializable {
    std::string m_board_name;
    std::filesystem::path m_location;
    std::vector<StageCode> m_stages;

    // ISerializable
    auto Serialize() const -> std::vector<std::byte>;
    auto Deserialize(const std::vector<std::byte>&) -> void; 
};

} // end of namespace kanabn

