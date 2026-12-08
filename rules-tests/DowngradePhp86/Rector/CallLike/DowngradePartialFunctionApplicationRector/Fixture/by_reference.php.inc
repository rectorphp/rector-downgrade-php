<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$matcher = preg_match('/a/', 'abc', ?);

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$matcher = (fn(&$matches) => preg_match('/a/', 'abc', $matches));

?>
