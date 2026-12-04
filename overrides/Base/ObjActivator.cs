using System.Reflection;

namespace ProjectZ.Base
{
    // 3DS port: no expression trees; the runtime's ConstructorInfo invokes the C++ constructor directly.
    public class ObjActivator
    {
        public delegate T ObjectActivator<T>(params object[] args);

        public static ObjectActivator<T> GetActivator<T>(ConstructorInfo ctor)
        {
            return args => (T)ctor.Invoke(args);
        }
    }
}
