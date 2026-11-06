#include "common.h"
#include "rw.h"
#include "AnisotropySupport.h"
#include "settings.h"
#include "CPatch.h"


RwBool IsAnisotropySupported()
{
	RWRETURN( (((const D3DCAPS8 *)RwD3D8GetCaps())->RasterCaps & D3DPRASTERCAPS_ANISOTROPY ) != 0 );
}

RwInt8 GetMaxSupportedMaxAnisotropy(void)
{
	RWRETURN((RwInt8)(((const D3DCAPS8 *)RwD3D8GetCaps())->MaxAnisotropy));
}

int GetAnisotropyForTexture(RwTexture *texture)
{	
	int anisotropy = 1;
	
	if ( IsAnisotropySupported() )
	{
		if ( texture->raster )
		{
			if ( RwRasterGetNumLevels(texture->raster) > 1 )
			{
				anisotropy = Clamp(Settings::GetInstance()->nAnisotropy, 1, GetMaxSupportedMaxAnisotropy());
				Settings::GetInstance()->nAnisotropy = anisotropy;
			}
		}	
		
		if ( D3D8AnisotTextureOffset > 0 )
			anisotropy = CONSTTEXTUREGETANISOT(texture);
	}
		
	return anisotropy;
}

void NAK patch_RwD3D8SetTexture()
{
	__asm
	{

		push    edi
		push    edx
		push    eax
		
		push    ebx
		call    GetAnisotropyForTexture
		pop     ebx
		
		mov     dword ptr [esp+(4*3)+14h+4h], eax
		
		pop     eax
		pop     edx
		pop     edi

		
		mov     ecx, 65BA65h
		jmp     ecx
	}
}

STARTPATCH
	{
		DBG("RW Aniso Support\n");
		
		CPatch::RedirectJump(0x65BA4A, patch_RwD3D8SetTexture);
	}
ENDPATCH