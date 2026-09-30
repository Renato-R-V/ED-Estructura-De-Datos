### Concepto clave
- MÉTODO TEÓRICO VS MÉTODO PRÁCTICO
  - **Teórico**: analizamos el algoritmo contando operaciones → obtenemos una función de coste (ej. O(n), O(n²)).
  - **Práctico**: ejecutamos el programa, medimos tiempos reales y ajustamos una curva con gnuplot.
  - **Diferencia**: el teórico nos da la **forma** de la curva (lineal, cuadrática...), el práctico nos da los **coeficientes reales** (a, b). Si al ajustar con gnuplot los puntos se parecen a la función teórica, el modelo es correcto. Si no, hay costes ocultos.

1- 
g++ busqueda_lineal.cpp -o busqueda_lineal

2-
sh ejecuciones - lineal.sh

3-
gnuplot

4-
plot "tiempos_busqueda.dat" 
// la extension da igual pero le ponemos .dat pq creamos un datos

5-
f(x)= a*x + y

6-
fit f(x) "tiempos_busqueda.dat" via a,y

7-
plot f(x), "tiempos_busqueda.dat"


Los tiempos de ejecicion de P1 - Material/ejecuciones_desc.sh son tan pequeños (ejecucion binaria) que no se pueden medir con precisió (los tiempos de ejecicion son demasiados pequeños q la variable cock time no los puede pillar 0.00000000000012313) por lo que se aplica un factor de escala int k = 1000000; para que los tiempos sean medibles. Esto se hace en el script de ejecuciones_desc.sh.
Cuando lo solucionas sale la LOGARTIMICA