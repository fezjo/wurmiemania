// 0081d4f4 FUN_0081d4f4 size=212

void FUN_0081d4f4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  ushort *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_18 = &LAB_0081d5da;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_20 = (undefined1 *)0x81d519;
  iVar2 = FUN_0081f064(*(int *)(param_4 + -8),*(int *)(param_4 + -0x18),param_3);
  *(undefined4 *)(param_4 + -0x14) = 0;
  if (*(short *)(*(int *)(param_4 + -8) + 0x6a) != 0) {
    puStack_20 = (undefined1 *)(param_4 + -0x14);
    puStack_24 = (undefined1 *)0x81d54b;
    (**(code **)(*(int *)(param_4 + -8) + 0x68))
              (*(undefined4 *)(*(int *)(param_4 + -8) + 0x6c),*(undefined4 *)(param_4 + -8),iVar2);
  }
  if (*(int *)(param_4 + -0x14) == 0) {
    puStack_20 = (undefined1 *)0x81d559;
    uVar3 = (**(code **)(iVar2 + -0xc))();
    *(undefined4 *)(param_4 + -0x14) = uVar3;
    if ((*(byte *)(param_4 + -9) & 4) != 0) {
      puVar1 = (ushort *)(*(int *)(param_4 + -0x14) + 0x1c);
      *puVar1 = *puVar1 | 1;
      puVar1 = (ushort *)(*(int *)(param_4 + -0x14) + 0x1c);
      *puVar1 = *puVar1 | 0x200;
    }
    puStack_24 = &LAB_0081d5ae;
    uStack_28 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_28;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(**(int **)(param_4 + -0x14) + 0x2c))
              (*(int **)(param_4 + -0x14),0xffffffff,*(undefined4 *)(*(int *)(param_4 + -8) + 0x28))
    ;
    *in_FS_OFFSET = uStack_28;
  }
  puVar1 = (ushort *)(*(int *)(param_4 + -0x14) + 0x1c);
  *puVar1 = *puVar1 | 1;
  *in_FS_OFFSET = uStack_1c;
  return;
}

