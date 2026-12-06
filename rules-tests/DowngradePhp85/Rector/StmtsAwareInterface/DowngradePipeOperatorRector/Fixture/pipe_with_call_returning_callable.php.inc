<?php

namespace Rector\Tests\DowngradePhp85\Rector\StmtsAwareInterface\DowngradePipeOperatorRector\Fixture;

$result = "  hello  " |> $processor->getCallback();
$result = "  hello  " |> Processor::getCallback();
$result = "  hello  " |> getCallback();

?>
-----
<?php

namespace Rector\Tests\DowngradePhp85\Rector\StmtsAwareInterface\DowngradePipeOperatorRector\Fixture;

$result = $processor->getCallback()("  hello  ");
$result = Processor::getCallback()("  hello  ");
$result = getCallback()("  hello  ");

?>
