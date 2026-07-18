module kanabn.data;

namespace kanabn {

auto Task::GetTaskCode() const -> std::size_t
{
    return m_task_code;
}

auto Project::GetProjectCode() const -> std::size_t
{
    return m_project_code;
}

auto Stage::GetStageCode() const ->StageCode
{
    return m_stage_code;
}

} // end of namespace kanabn
