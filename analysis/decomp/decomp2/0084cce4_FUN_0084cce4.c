// 0084cce4 FUN_0084cce4 size=44

undefined1 FUN_0084cce4(int param_1)

{
  byte bVar1;
  uint uVar2;
  
  uVar2 = (uint)*(byte *)(param_1 + 0x3c);
  if ((*(byte *)(param_1 + 0x3c) == 2) && (*(int *)(param_1 + 100) != 0)) {
    bVar1 = FUN_0084cce4(*(int *)(param_1 + 100));
    uVar2 = (uint)(byte)(&DAT_008c2c70)[bVar1 & 0x7f];
  }
  return (&DAT_008c2c74)[uVar2 & 0x7f];
}

