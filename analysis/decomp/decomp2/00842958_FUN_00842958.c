// 00842958 FUN_00842958 size=374

void FUN_00842958(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int local_18 [4];
  int local_8;
  
  iVar1 = *(int *)(param_1 + 4);
  if (iVar1 == 0) {
    return;
  }
  if (*(char *)(iVar1 + 0x57) == '\0') {
    return;
  }
  if (*(int *)(*(int *)(param_1 + 0x1c) + 0x6c) != 0) {
    return;
  }
  *(undefined1 *)(iVar1 + 0x9c) = *(undefined1 *)(*(int *)(param_1 + 0x14) + 0x10);
  local_8 = param_1;
  iVar1 = FUN_00842708(param_1,'\x02');
  iVar2 = FUN_00842708(local_8,'\x01');
  uVar3 = FUN_00842928();
  if ((char)uVar3 != '\0') {
    if (*(char *)(*(int *)(local_8 + 0x14) + 0x10) == '\x01') {
      iVar1 = iVar1 - *(int *)(*(int *)(local_8 + 0x1c) + 0xc);
    }
    else {
      iVar2 = iVar2 - *(int *)(*(int *)(local_8 + 0x1c) + 0xc);
    }
  }
  iVar4 = FUN_00842ba8(local_8);
  if ((iVar4 == 0) &&
     (((*(int *)(local_8 + 0x14) == *(int *)(*(int *)(local_8 + 0x1c) + 100) ||
       (*(char *)(*(int *)(local_8 + 0x14) + 0x10) !=
        *(char *)(*(int *)(*(int *)(local_8 + 0x1c) + 100) + 0x10))) ||
      (iVar4 = FUN_00842ad0(local_8), *(int *)(*(int *)(local_8 + 0x1c) + 0x68) <= iVar4)))) {
    if (*(char *)(*(int *)(local_8 + 0x14) + 0x10) ==
        *(char *)(*(int *)(*(int *)(local_8 + 0x1c) + 100) + 0x10)) goto LAB_00842a7e;
    iVar4 = FUN_00842ad0(local_8);
    iVar5 = FUN_00842ad0(*(int *)(*(int *)(local_8 + 0x1c) + 100));
    if (iVar5 <= iVar4) goto LAB_00842a7e;
  }
  if (*(char *)(*(int *)(local_8 + 0x14) + 0x10) == '\x01') {
    iVar2 = iVar2 - *(int *)(*(int *)(local_8 + 0x1c) + 0xc);
  }
  else {
    iVar1 = iVar1 - *(int *)(*(int *)(local_8 + 0x1c) + 0xc);
  }
LAB_00842a7e:
  piVar6 = local_18;
  iVar4 = FUN_0084269c(local_8,'\x01');
  iVar5 = FUN_0084269c(local_8,'\x02');
  FUN_00817c9c(iVar5,iVar4,iVar1,piVar6,iVar2);
  (**(code **)**(undefined4 **)(local_8 + 0x1c))
            (*(undefined4 **)(local_8 + 0x1c),*(undefined4 *)(local_8 + 4),local_18);
  FUN_00839a7c(*(int **)(local_8 + 4),local_18);
  return;
}

