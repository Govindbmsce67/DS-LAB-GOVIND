#include &lt;stdio.h&gt;
#define MAX 20
int a[MAX][MAX], visited[MAX];
int n;
void dfs(int v)
{
int i;
visited[v] = 1;
printf(&quot;%d &quot;, v);
for (i = 0; i &lt; n; i++)
{
if (a[v][i] == 1 &amp;&amp; visited[i] == 0)
dfs(i);
}
}
int main()
{
int i, j, connected = 1;
printf(&quot;Enter the number of vertices: &quot;);
scanf(&quot;%d&quot;, &amp;n);
printf(&quot;Enter the adjacency matrix:\n&quot;);

for (i = 0; i &lt; n; i++)
for (j = 0; j &lt; n; j++)
scanf(&quot;%d&quot;, &amp;a[i][j]);
for (i = 0; i &lt; n; i++)
visited[i] = 0;
printf(&quot;DFS traversal starting from vertex 0: &quot;);
dfs(0);
printf(&quot;\n&quot;);
for (i = 0; i &lt; n; i++)
{
if (visited[i] == 0)
{
connected = 0;
break;
}
}
if (connected == 1)
printf(&quot;The graph is connected\n&quot;);
else
printf(&quot;The graph is not connected\n&quot;);
return 0;
}
