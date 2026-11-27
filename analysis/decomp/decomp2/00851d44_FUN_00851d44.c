// 00851d44 FUN_00851d44 size=111

void FUN_00851d44(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  int aiStackY_17f8 [1525];
  int *piVar5;
  int local_1c;
  
  bVar4 = 0;
  iVar1 = FUN_00839b04(param_1);
  iVar2 = FUN_0082c220(iVar1,*(int *)(param_1[0x83] + 0x10));
  piVar5 = &stack0xffffffe4;
  iVar3 = FUN_00839ac0(param_1);
  iVar1 = param_1[0x82];
  iVar3 = FUN_0082c220(*(int *)(iVar1 + 0x10),iVar3);
  FUN_00817c9c(-*(int *)(iVar1 + 0xc),-*(int *)(param_1[0x83] + 0xc),iVar3,piVar5,iVar2);
  piVar5 = param_2 + (uint)bVar4 * -2 + 1;
  *param_2 = local_1c;
  *piVar5 = aiStackY_17f8[(uint)bVar4 * -2 + 0x5f8];
  piVar5[(uint)bVar4 * -2 + 1] = aiStackY_17f8[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9];
  (piVar5 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1] =
       (aiStackY_17f8 + (uint)bVar4 * -2 + (uint)bVar4 * -2 + 0x5f9)[(uint)bVar4 * -2 + 1];
  FUN_0083c8f4();
  return;
}

