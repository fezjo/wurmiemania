// 0085c898 FUN_0085c898 size=473

void FUN_0085c898(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  FUN_0085c400(*(int *)(param_1 + 0x4c));
  FUN_0085c400(*(int *)(param_1 + 0x50));
  iVar2 = *(int *)(param_1 + 0x20);
  iVar3 = -iVar2;
  iVar5 = *(int *)(param_1 + 0x24);
  iVar6 = -iVar5;
  cVar1 = *(char *)(param_1 + 0x28);
  if (cVar1 == '\x01') {
    iVar2 = *(int *)(param_1 + 0x4c);
    *(int *)(iVar2 + 0x48) = iVar3;
    *(int *)(iVar2 + 0x4c) = iVar6;
    *(undefined4 *)(iVar2 + 0xc) = 2;
    *(undefined4 *)(iVar2 + 4) = 0;
    *(undefined4 *)(iVar2 + 8) = 4;
    uVar4 = FUN_00802b60();
    *(undefined4 *)(iVar2 + 100) = uVar4;
    FUN_0085c410(iVar2,param_1);
    *(undefined4 *)(iVar2 + 0x3c) = 4;
    *(int *)(iVar2 + 0x40) = iVar2 + 100;
  }
  else if (cVar1 == '\x02') {
    iVar2 = *(int *)(param_1 + 0x4c);
    *(int *)(iVar2 + 0x48) = iVar3;
    *(int *)(iVar2 + 0x4c) = iVar6;
    *(undefined4 *)(iVar2 + 0xc) = 2;
    *(undefined4 *)(iVar2 + 4) = 0;
    *(undefined4 *)(iVar2 + 8) = 4;
    uVar4 = FUN_00802b60();
    *(undefined4 *)(iVar2 + 0x80) = uVar4;
    *(undefined4 *)(iVar2 + 0x84) = 0;
    *(undefined4 *)(iVar2 + 0x88) = 0;
    iVar5 = FUN_0085c3f0(*(int *)(param_1 + 0x38));
    *(int *)(iVar2 + 0x8c) = iVar5;
    FUN_0085c410(iVar2,param_1);
    *(undefined4 *)(iVar2 + 0x3c) = 0x10;
    *(int *)(iVar2 + 0x40) = iVar2 + 0x80;
  }
  else if (cVar1 == '\x03') {
    iVar3 = *(int *)(param_1 + 0x4c);
    FUN_0080315c((undefined4 *)(iVar3 + 0x48),8,0);
    *(undefined4 *)(iVar3 + 0xc) = 1;
    *(undefined4 *)(iVar3 + 4) = 0;
    *(int *)(iVar3 + 0x68) = iVar2;
    *(undefined4 *)(iVar3 + 0x6c) = *(undefined4 *)(param_1 + 0x18);
    *(int *)(iVar3 + 0x70) = -*(int *)(param_1 + 0x18);
    *(undefined4 *)(iVar3 + 0x74) = 0;
    *(undefined4 *)(iVar3 + 0x78) = 0;
    *(undefined4 *)(iVar3 + 0x7c) = 0;
    FUN_0085c410(iVar3,param_1);
    *(undefined4 *)(iVar3 + 0x3c) = 0x18;
    *(int *)(iVar3 + 0x40) = iVar3 + 0x68;
    iVar2 = *(int *)(param_1 + 0x50);
    FUN_0080315c((undefined4 *)(iVar2 + 0x48),8,0);
    *(undefined4 *)(iVar2 + 0xc) = 1;
    *(undefined4 *)(iVar2 + 4) = 4;
    *(int *)(iVar2 + 0x68) = iVar5;
    *(undefined4 *)(iVar2 + 0x6c) = *(undefined4 *)(param_1 + 0x1c);
    *(int *)(iVar2 + 0x70) = -*(int *)(param_1 + 0x1c);
    *(undefined4 *)(iVar2 + 0x74) = 0;
    *(undefined4 *)(iVar2 + 0x78) = 0;
    *(undefined4 *)(iVar2 + 0x7c) = 0;
    FUN_0085c410(iVar2,param_1);
    *(undefined4 *)(iVar2 + 0x3c) = 0x18;
    *(int *)(iVar2 + 0x40) = iVar2 + 0x68;
  }
  return;
}

