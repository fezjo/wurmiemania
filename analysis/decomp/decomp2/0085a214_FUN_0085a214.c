// 0085a214 FUN_0085a214 size=37

void FUN_0085a214(int param_1)

{
  if (*(ushort *)(param_1 + 0x8a) != 0) {
    KillTimer((HWND)0x0,(uint)*(ushort *)(param_1 + 0x8a));
    *(undefined2 *)(param_1 + 0x8a) = 0;
  }
  return;
}

