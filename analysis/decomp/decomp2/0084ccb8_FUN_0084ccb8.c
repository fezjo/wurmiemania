// 0084ccb8 FUN_0084ccb8 size=44

undefined1 FUN_0084ccb8(int param_1)

{
  byte bVar1;
  uint uVar2;
  
  uVar2 = (uint)*(byte *)(param_1 + 0x3b);
  if ((*(byte *)(param_1 + 0x3b) == 2) && (*(int *)(param_1 + 100) != 0)) {
    bVar1 = FUN_0084ccb8(*(int *)(param_1 + 100));
    uVar2 = (uint)(byte)(&DAT_008c2c70)[bVar1 & 0x7f];
  }
  return (&DAT_008c2c74)[uVar2 & 0x7f];
}

