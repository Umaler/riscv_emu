export module ExtensionBase;

template <typename T>
concept ExtensionConcept = requires(T t)
{
    {T::isInstructionBelongs(T::RawInstructionType)} -> bool;
    {T::isInstructionBelongs(T::executeInstruction, )} -> bool;
};
