// 0081e588 FUN_0081e588 size=78

void FUN_0081e588(undefined4 *param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 *local_14;
  undefined1 local_10;
  int local_c;
  undefined1 local_8;
  
  iVar2 = 0;
  FUN_00804988(param_2,param_1);
  while( true ) {
    cVar1 = FUN_00818ce4(*param_2);
    if (cVar1 != '\0') break;
    iVar2 = iVar2 + 1;
    local_10 = 0xb;
    local_8 = 0;
    local_14 = param_1;
    local_c = iVar2;
    FUN_008099e0((byte *)"%s_%d",&local_14,1,param_2);
  }
  return;
}

