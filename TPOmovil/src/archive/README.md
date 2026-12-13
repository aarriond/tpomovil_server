## info2_2026 - LPC845

## Descripción

TPO - código y documentación del proyecto de simulación de un automóvil para **LPC845** (MCUXpresso). Incluye las especificaciones del TPO, los diagramas de bloques y el modelado de las cuatro máquinas de estados finitas (`Auto`, `MedidorCombustible`, `Motor`, `TransmisionCaja`) en uModelFactory (`documentacion/TPO.umf`).

**Para el código del MCUXPRESSO:** https://github.com/aarriond/tpomovil_server  
**Para el desarrollo de hardware:** https://github.com/aarriond/tpomovil_cad  
**Para el código de la UI:** https://github.com/aarriond/tpomovil_ui  

## Organización del proyecto:

**main**: rama principal, a partir de la tag "proyecto inicial" solo tiene que contener código que funcione todo lo que tiene implementado. Rama protegida para hacer pull request.  
**release/version:** bajo /release vamos a ir juntando las distintas ramas que correspondan a los desarrollos que cada uno haga. La idea es que las versiones que contenga la rama release concentren los cambios y una vez probadas se hagan los PR a main.   
**feature/issuenumber:** cada issue idealmente debe atender una sola cosa para evitar conflictos de desarrollo que luego puedan ser mergeados a la rama de testing (release).   
