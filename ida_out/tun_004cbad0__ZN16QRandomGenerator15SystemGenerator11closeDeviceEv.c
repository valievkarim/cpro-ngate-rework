// EA 0x4cbad0 _ZN16QRandomGenerator15SystemGenerator11closeDeviceEv
__int64 __fastcall QRandomGenerator::SystemGenerator::closeDevice(QRandomGenerator::SystemGenerator *this)
{
  __int64 result; // rax

  if ( dword_CE088C - 1 >= 0 )
    return qt_safe_close(dword_CE088C - 1);
  return result;
}
