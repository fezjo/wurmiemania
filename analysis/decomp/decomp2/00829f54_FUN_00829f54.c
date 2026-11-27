// 00829f54 FUN_00829f54 size=113

void FUN_00829f54(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte bVar5;
  undefined4 auStack_60 [5];
  undefined4 uStack_4c;
  
  bVar5 = 0;
  piVar1 = (int *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',param_3);
  (**(code **)(*param_1 + 0x58))(param_1,piVar1);
  (**(code **)*piVar1)();
  FUN_0081b8d0(piVar1);
  puVar3 = (undefined4 *)(param_1[10] + 0x18);
  puVar4 = auStack_60;
  for (iVar2 = 0x15; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + (uint)bVar5 * -2 + 1;
    puVar4 = puVar4 + (uint)bVar5 * -2 + 1;
  }
  uStack_4c = 0;
  FUN_0082a534((int)param_1);
  FUN_0080de98(param_1 + 0xb);
  FUN_0082a7a4((int)param_1,0,0,piVar1,*(undefined1 *)(param_1[10] + 0x70),auStack_60);
  return;
}

