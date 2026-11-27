// 00842e9c FUN_00842e9c size=113

void FUN_00842e9c(int param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  int aiStackY_17f8 [1525];
  int *piVar6;
  int local_1c;
  
  bVar5 = 0;
  iVar1 = FUN_00842e1c(param_1,param_2,(int)param_3);
  if (iVar1 == 0) {
    FUN_0080315c(param_3,0x10,0);
  }
  else {
    iVar2 = FUN_00842708(iVar1,'\x01');
    piVar6 = &stack0xffffffe4;
    iVar3 = FUN_00842708(iVar1,'\x02');
    iVar4 = FUN_0084269c(iVar1,'\x01');
    iVar1 = FUN_0084269c(iVar1,'\x02');
    FUN_00817c9c(iVar1,iVar4,iVar3,piVar6,iVar2);
    piVar6 = param_3 + (uint)bVar5 * -2 + 1;
    *param_3 = local_1c;
    *piVar6 = aiStackY_17f8[(uint)bVar5 * -2 + 0x5f8];
    piVar6[(uint)bVar5 * -2 + 1] = aiStackY_17f8[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
    (piVar6 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
         (aiStackY_17f8 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
  }
  return;
}

