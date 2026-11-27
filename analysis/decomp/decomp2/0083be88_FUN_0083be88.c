// 0083be88 FUN_0083be88 size=137

void FUN_0083be88(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int in_stack_00000004;
  int local_24 [4];
  int local_14 [2];
  int local_c;
  int local_8;
  
  piVar3 = (int *)(in_stack_00000004 + -4);
  FUN_00817c4c(*(undefined4 *)(*piVar3 + 0x40),*(undefined4 *)(*piVar3 + 0x44),local_14);
  FUN_00839bd4(*(int **)(*piVar3 + 0x30),local_14,&local_c);
  iVar1 = *(int *)(*(int *)(in_stack_00000004 + -8) + 8);
  piVar2 = *(int **)(*piVar3 + 0x30);
  FUN_00817c9c((piVar2[0x10] + *(int *)(iVar1 + 0x44)) - local_c,
               (piVar2[0x11] + *(int *)(iVar1 + 0x48)) - local_8,
               ((*(int *)(iVar1 + 0x4c) - *(int *)(iVar1 + 0x44)) + piVar2[0x12]) -
               *(int *)(*piVar3 + 0x48),local_24,
               ((*(int *)(iVar1 + 0x50) - *(int *)(iVar1 + 0x48)) + piVar2[0x13]) -
               *(int *)(*piVar3 + 0x4c));
  FUN_00839a7c(piVar2,local_24);
  return;
}

