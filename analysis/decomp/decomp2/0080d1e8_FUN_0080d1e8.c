// 0080d1e8 FUN_0080d1e8 size=64

char * FUN_0080d1e8(byte *param_1,char param_2)

{
  char *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = thunk_FUN_00809476((char *)param_1,param_2);
  while( true ) {
    if (pcVar1 == (char *)0x0) {
      return (char *)0x0;
    }
    uVar2 = FUN_0080cd8c(param_1,(int)pcVar1 - (int)param_1);
    if ((char)uVar2 == '\0') break;
    if ((char)uVar2 == '\x01') {
      pcVar1 = pcVar1 + 1;
    }
    pcVar1 = thunk_FUN_00809476(pcVar1 + 1,param_2);
  }
  return pcVar1;
}

