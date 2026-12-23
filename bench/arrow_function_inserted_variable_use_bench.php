<?php

declare(strict_types=1);

/**
 * Benchmark for ArrowFunctionToAnonymousFunctionRector.
 *
 * appendUsesFromInsertedVariable() visits every variable of the arrow function body. It must not add
 * a variable to "use" twice, so it checks the uses already there - only for a variable about to be
 * added, not for every variable the scope already knows, which is the common case.
 *
 * This bench drives refactor() over many arrow functions that read several outer variables, to
 * confirm the check adds no cost there.
 * CPU (user+sys) is the reliable metric; wall is noisy.
 */

use PhpParser\Node\Expr\ArrowFunction;
use Rector\DependencyInjection\LazyContainerFactory;
use Rector\DowngradePhp74\Rector\ArrowFunction\ArrowFunctionToAnonymousFunctionRector;
use Rector\PhpParser\Node\BetterNodeFinder;
use Rector\Testing\TestingParser\TestingParser;

require __DIR__ . '/../vendor/autoload.php';

const ARROW_FUNCTIONS = 300;
const REPEAT = 200;

$rectorConfig = (new LazyContainerFactory())->create();
$rectorConfig->boot();

/** @var TestingParser $testingParser */
$testingParser = $rectorConfig->make(TestingParser::class);

/** @var BetterNodeFinder $betterNodeFinder */
$betterNodeFinder = $rectorConfig->make(BetterNodeFinder::class);

$rector = $rectorConfig->make(ArrowFunctionToAnonymousFunctionRector::class);

$source = "<?php\n\nnamespace Bench;\n\nfunction run(\$items, \$first, \$second, \$third, \$fourth)\n{\n";
for ($i = 0; $i < ARROW_FUNCTIONS; ++$i) {
    // arrow functions that read outer variables, the scope knows them all
    $source .= "    \$result{$i} = array_map(fn(\$item) => \$first . \$second . \$third . \$fourth . \$item, \$items);\n";
}
$source .= "}\n";

$sourceFilePath = tempnam(sys_get_temp_dir(), 'bench_') . '.php';
file_put_contents($sourceFilePath, $source);

$stmts = $testingParser->parseFileToDecoratedNodes($sourceFilePath);

/** @var ArrowFunction[] $arrowFunctions */
$arrowFunctions = $betterNodeFinder->findInstanceOf($stmts, ArrowFunction::class);

$cpuSeconds = static function (): float {
    $usage = getrusage();
    return $usage['ru_utime.tv_sec'] + $usage['ru_utime.tv_usec'] / 1_000_000
        + $usage['ru_stime.tv_sec'] + $usage['ru_stime.tv_usec'] / 1_000_000;
};

$run = static function () use ($rector, $arrowFunctions): void {
    foreach ($arrowFunctions as $arrowFunction) {
        $rector->refactor($arrowFunction);
    }
};

$run();

$wallStart = microtime(true);
$cpuStart = $cpuSeconds();

for ($repeat = 0; $repeat < REPEAT; ++$repeat) {
    $run();
}

$cpu = $cpuSeconds() - $cpuStart;
$wall = microtime(true) - $wallStart;

@unlink($sourceFilePath);

$totalCalls = REPEAT * count($arrowFunctions);

printf('arrow functions: %d, repeats: %d, refactor() calls: %d%s', count($arrowFunctions), REPEAT, $totalCalls, PHP_EOL);
printf('CPU:  %.4f s  (%.3f us/call)%s', $cpu, $cpu / $totalCalls * 1_000_000, PHP_EOL);
printf('wall: %.4f s%s', $wall, PHP_EOL);
