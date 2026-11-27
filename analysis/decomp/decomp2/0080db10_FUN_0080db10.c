// 0080db10 FUN_0080db10 size=119

void FUN_0080db10(int param_1,undefined4 *param_2)

{
  uint uVar1;
  DWORD DVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  
  uVar1 = FUN_0080daf8();
  DVar2 = GetCurrentThreadId();
  for (puVar3 = *(undefined4 **)(param_1 + 4 + (uVar1 & 0xff) * 4);
      (puVar3 != (undefined4 *)0x0 && (DVar2 != puVar3[1])); puVar3 = (undefined4 *)*puVar3) {
  }
  if (puVar3 == (undefined4 *)0x0) {
    puVar3 = FUN_0080db98(param_1);
    if (puVar3 == (undefined4 *)0x0) {
      puVar3 = FUN_00808834(0x10);
      puVar3[1] = DVar2;
      puVar3[2] = 0x7fffffff;
      *puVar3 = puVar3;
      uVar4 = FUN_0080da98((undefined4 *)(param_1 + 4 + (uVar1 & 0xff) * 4),puVar3);
      *puVar3 = uVar4;
    }
  }
  *param_2 = puVar3;
  return;
}

