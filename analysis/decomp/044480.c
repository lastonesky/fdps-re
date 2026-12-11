// __init_8087  @0x44480-0x444AF
// Hex-Rays decompilation, verbatim.
int _init_8087()
{
  if ( byte_60395 != 0 )
  {
    off_6144C[0] = _save_8087;
    off_61450 = _rest_8087;
  }
  return _init_80x87(a1: (unsigned __int16)word_61448);
}
