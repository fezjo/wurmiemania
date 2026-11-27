// 0085f2cc FUN_0085f2cc size=130

void FUN_0085f2cc(int *param_1)

{
  code *pcVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_1 != (int *)0x0) {
    *param_1 = 0;
  }
  if (DAT_008c7ee0 == (int *)0x0) {
    puStack_1c = &LAB_0085f32b;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    FUN_008062d4((int *)&DAT_008c7ee0);
    pcVar1 = (code *)FUN_0085b704("DInput.dll","DirectInputCreateA");
    (*pcVar1)();
    *in_FS_OFFSET = uStack_20;
  }
  puStack_18 = (undefined1 *)0x85f34d;
  FUN_008062ec(param_1,DAT_008c7ee0);
  if (DAT_008c7ee0 != (int *)0x0) {
    DAT_008c7ee4 = DAT_008c7ee4 + 1;
  }
  return;
}

